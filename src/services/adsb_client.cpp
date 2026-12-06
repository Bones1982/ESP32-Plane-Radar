#include "services/adsb_client.h"

#include <HTTPClient.h>
#include <WiFiClientSecure.h>

#include <ArduinoJson.h>

#include <freertos/FreeRTOS.h>
#include <freertos/semphr.h>

#include <cstring>
#include <ctime>
#include "services/position_root_ca.h"

#include "config.h"
#include "services/radar_location.h"
#include "services/united_hubs.h"
#include "services/trail_store.h"
#include "services/aircraft_filter.h"
#include "services/airline_trail_filter.h"
#include "services/agl.h"
#include "services/trail_altitude_rule.h"
#include "services/hub_weather.h"
#include "services/json_array_cursor.h"
#include "services/http_body_framing.h"

namespace services::adsb {

namespace {

constexpr char kApiBase[] = "https://opendata.adsb.fi/api/v3/lat/";
constexpr float kKmPerNm = 1.852f;
constexpr int kConnectTimeoutMs = 5000;  // TLS handshake needs room
constexpr unsigned long kRequestTimeoutMs = 12000;

Aircraft s_aircraft[kMaxAircraft];
AltitudeTrends s_altitude_trends;
size_t s_aircraft_count = 0;
unsigned long s_last_update_ms = 0;
bool s_cached=false;
OtherAirlineCounts s_airliners[hubs::kHubCount]={};
OtherAirlineTrends s_other_trends;
uint32_t s_airliner_stamp[hubs::kHubCount]={};
TrailFix s_trails[kMaxTrailAircraft];
size_t s_trail_count=0;
uint8_t s_trail_hub=0;
unsigned long s_trail_stamp=0;
PollFn s_poll_fn = nullptr;
SemaphoreHandle_t s_mutex = nullptr;

/** Publish parsed aircraft to the shared buffer atomically. */
bool publish(Aircraft* src,size_t count,const TrailFix* trails,size_t trail_count,uint8_t hub,uint32_t stamp,uint32_t center_revision) {
  if (s_mutex != nullptr) {
    xSemaphoreTake(s_mutex, portMAX_DELAY);
  }
  if(location::snapshot().revision!=center_revision){
    if(s_mutex!=nullptr)xSemaphoreGive(s_mutex);
    return false; // A previous hub's in-flight request must not reappear.
  }
  for (size_t i = 0; i < count; ++i) {
    s_aircraft[i] = src[i];
    if(!src[i].is_other_airline)s_aircraft[i].trend=s_altitude_trends.report(src[i].hex,src[i].trend_altitude_ft,
                                               src[i].altitude_source,millis());
    src[i].trend=s_aircraft[i].trend;
  }
  s_aircraft_count = count;
  s_last_update_ms=stamp;s_cached=false;
  std::memcpy(s_trails,trails,sizeof(TrailFix)*trail_count);
  s_trail_count=trail_count;s_trail_hub=hub;s_trail_stamp=stamp;
  if (s_mutex != nullptr) {
    xSemaphoreGive(s_mutex);
  }
  return true;
}

void pollNetwork() {
  if (s_poll_fn != nullptr) {
    s_poll_fn();
  }
}

int performGetWithPoll(HTTPClient& http) {
  http.setConnectTimeout(kConnectTimeoutMs);
  const unsigned long deadline = millis() + kRequestTimeoutMs;
  while (millis() < deadline) {
    pollNetwork();
    const int code = http.GET();
    if (code > 0) {
      return code;
    }
    if (code != HTTPC_ERROR_CONNECTION_REFUSED &&
        code != HTTPC_ERROR_NOT_CONNECTED) {
      return code;
    }
    delay(5);
  }
  return HTTPC_ERROR_READ_TIMEOUT;
}

/**
 * Pumps the socket one byte at a time, in blocks, without buffering the whole
 * response.
 *
 * Each refill runs the network poll callback, which is why HTTPClient's own
 * body readers (getString/writeToStream) can't be used here -- they block
 * without giving the fetch task a chance to poll. That also means they can't
 * de-chunk for us, so the wire image comes out raw and BodyFramer unwraps it.
 *
 * Where the body ends is BodyFramer's business, not this class's: it stops
 * pulling at the right byte. Reading a little past that point into buffer_ is
 * harmless while the connection is torn down after every fetch.
 */
class PollingSocketSource {
 public:
  PollingSocketSource(HTTPClient& http, WiFiClient& stream,
                      unsigned long deadline,uint32_t revision)
      : http_(&http), stream_(&stream), deadline_(deadline),revision_(revision) {}

  /** Next raw byte, or -1 once the socket closes or the deadline passes. */
  int read() {
    if (pos_ >= len_ && !refill()) {
      return -1;
    }
    return static_cast<unsigned char>(buffer_[pos_++]);
  }

 private:
  bool refill() {
    pos_ = 0;
    len_ = 0;
    while (millis() < deadline_) {
      if(location::snapshot().revision!=revision_)return false;
      pollNetwork();
      const int available = stream_->available();
      if (available > 0) {
        const int to_read = available > static_cast<int>(sizeof(buffer_))
                                ? static_cast<int>(sizeof(buffer_))
                                : available;
        const int read_bytes = stream_->readBytes(buffer_, to_read);
        if (read_bytes > 0) {
          len_ = static_cast<size_t>(read_bytes);
          return true;
        }
      }
      if (!http_->connected() && stream_->available() <= 0) {
        break;  // server closed and the socket is drained
      }
      delay(1);
    }
    return false;
  }

  HTTPClient* http_;
  WiFiClient* stream_;
  unsigned long deadline_;
  uint32_t revision_;
  char buffer_[512];
  size_t pos_ = 0;
  size_t len_ = 0;
};

using BodyReader = services::http::BodyFramer<PollingSocketSource>;

float kmToNauticalMiles(float km) { return km / kKmPerNm; }

bool readJsonFloat(const JsonObject& obj, const char* key, float* out) {
  if (obj[key].is<float>() || obj[key].is<double>() || obj[key].is<int>()) {
    *out = obj[key].as<float>();
    return true;
  }
  return false;
}

float pickNoseHeading(const JsonObject& plane) {
  float v = 0.0f;
  if (readJsonFloat(plane, "true_heading", &v)) {
    return v;
  }
  if (readJsonFloat(plane, "mag_heading", &v)) {
    return v;
  }
  if (readJsonFloat(plane, "track", &v)) {
    return v;
  }
  if (readJsonFloat(plane, "dir", &v)) {
    return v;
  }
  return 0.0f;
}

float pickTrackHeading(const JsonObject& plane) {
  float v = 0.0f;
  if (readJsonFloat(plane, "track", &v)) {
    return v;
  }
  if (readJsonFloat(plane, "true_heading", &v)) {
    return v;
  }
  if (readJsonFloat(plane, "mag_heading", &v)) {
    return v;
  }
  if (readJsonFloat(plane, "dir", &v)) {
    return v;
  }
  return 0.0f;
}

float pickGroundSpeed(const JsonObject& plane) {
  float v = 0.0f;
  if (readJsonFloat(plane, "gs", &v)) {
    return v;
  }
  if (readJsonFloat(plane, "tas", &v)) {
    return v;
  }
  if (readJsonFloat(plane, "ias", &v)) {
    return v;
  }
  return 0.0f;
}

bool isOnGround(const JsonObject& plane) {
  if (!plane["alt_baro"].is<const char*>()) {
    return false;
  }
  return strcmp(plane["alt_baro"].as<const char*>(), "ground") == 0;
}

void copyJsonStringTrimmed(const JsonObject& obj, const char* key, char* out,
                           size_t out_len) {
  out[0] = '\0';
  if (out_len == 0 || !obj[key].is<const char*>()) {
    return;
  }
  const char* s = obj[key].as<const char*>();
  size_t n = strnlen(s, out_len - 1);
  while (n > 0 && s[n - 1] == ' ') {
    --n;
  }
  memcpy(out, s, n);
  out[n] = '\0';
}

void formatAltitudeTag(const JsonObject& plane, char* out, size_t out_len) {
  out[0] = '\0';
  if (out_len == 0) {
    return;
  }

  if (plane["alt_baro"].is<const char*>()) {
    const char* s = plane["alt_baro"].as<const char*>();
    if (strcmp(s, "ground") == 0) {
      strncpy(out, "GND", out_len - 1);
      out[out_len - 1] = '\0';
      return;
    }
  }

  float alt = 0.0f;
  if (readJsonFloat(plane, "alt_baro", &alt) ||
      readJsonFloat(plane, "alt_geom", &alt)) {
    snprintf(out, out_len, "%d ft", static_cast<int>(lroundf(alt)));
  }
}

void fillTagFields(Aircraft* ac, const JsonObject& plane) {
  copyJsonStringTrimmed(plane, "flight", ac->callsign, sizeof(ac->callsign));
  if (ac->callsign[0] == '\0') {
    copyJsonStringTrimmed(plane, "hex", ac->callsign, sizeof(ac->callsign));
  }

  copyJsonStringTrimmed(plane, "t", ac->type, sizeof(ac->type));
  formatAltitudeTag(plane, ac->alt, sizeof(ac->alt));
}

}  // namespace

void init() {
  if (s_mutex == nullptr) {
    s_mutex = xSemaphoreCreateMutex();
  }
}

void clear() {
  if(s_mutex!=nullptr)xSemaphoreTake(s_mutex,portMAX_DELAY);
  s_aircraft_count=0;s_last_update_ms=0;s_altitude_trends=AltitudeTrends{};
  s_trail_count=0;s_trail_stamp=0;s_cached=false;
  if(s_mutex!=nullptr)xSemaphoreGive(s_mutex);
}

void restoreHub(uint8_t hub){
  clear();
  if(s_mutex!=nullptr)xSemaphoreTake(s_mutex,portMAX_DELAY);
  uint32_t stamp=0;s_aircraft_count=trail_store::loadTargets(hub,s_aircraft,kMaxAircraft,&stamp);
  s_last_update_ms=stamp;s_cached=stamp!=0;
  if(s_mutex!=nullptr)xSemaphoreGive(s_mutex);
  Serial.printf("Hub %s: cached %u targets, age %lu seconds\n",hubs::kHubs[hub].code,
                static_cast<unsigned>(s_aircraft_count),stamp?(millis()-stamp)/1000:0);
}
void visitTrailFixes(TrailVisitor visitor,void* context,unsigned long* last_update){
  if(s_mutex!=nullptr)xSemaphoreTake(s_mutex,portMAX_DELAY);
  if(s_trail_stamp && s_trail_stamp!=*last_update){
    for(size_t i=0;i<s_trail_count;++i)visitor(s_trails[i],s_trail_hub,context);
    *last_update=s_trail_stamp;
  }
  if(s_mutex!=nullptr)xSemaphoreGive(s_mutex);
}

void setPollFn(PollFn fn) { s_poll_fn = fn; }

OtherAirlineCounts otherAirlineCounts(){
  if(s_mutex)xSemaphoreTake(s_mutex,portMAX_DELAY);
  const auto h=location::snapshot().hub_index;
  OtherAirlineCounts counts{};
  if(s_airliner_stamp[h] && millis()-s_airliner_stamp[h]<=120000){
    counts=s_airliners[h];

  }
  if(s_mutex)xSemaphoreGive(s_mutex);
  return counts;
}

size_t aircraftCount() { return s_aircraft_count; }

const Aircraft* aircraftList() { return s_aircraft; }

unsigned long lastUpdateMs() { return s_last_update_ms; }

size_t snapshotAircraft(Aircraft* out, size_t max_out,
                        unsigned long* out_last_update_ms,bool* out_cached) {
  if (s_mutex != nullptr) {
    xSemaphoreTake(s_mutex, portMAX_DELAY);
  }
  const size_t count =
      s_aircraft_count < max_out ? s_aircraft_count : max_out;
  if(out_cached)*out_cached=s_cached;
  for (size_t i = 0; i < count; ++i) {
    out[i] = s_aircraft[i];
  }
  if (out_last_update_ms != nullptr) {
    *out_last_update_ms = s_last_update_ms;
  }
  if (s_mutex != nullptr) {
    xSemaphoreGive(s_mutex);
  }
  return count;
}

bool fetchUpdate(double center_lat,double center_lon,float fetch_radius_km){
  const auto center=location::snapshot();
  if(center.lat!=center_lat || center.lon!=center_lon)return false;
  return fetchHub(center.hub_index,fetch_radius_km);
}

bool fetchHub(uint8_t hub_index,float fetch_radius_km){
  if(hub_index>=hubs::kHubCount)return false;
  const auto request_center=location::snapshot();
  const double center_lat=hubs::kHubs[hub_index].lat,center_lon=hubs::kHubs[hub_index].lon;
  if (time(nullptr) < 1700000000) {
    Serial.println("adsb.fi: waiting for NTP time for verified HTTPS");
    return false;
  }
  const float dist_nm = kmToNauticalMiles(fetch_radius_km);

  String url = kApiBase;
  url += String(center_lat, 6);
  url += "/lon/";
  url += String(center_lon, 6);
  url += "/dist/";
  url += String(static_cast<int>(ceilf(dist_nm)));

  // Keep only the fields we render; the rest never reaches RAM.
  JsonDocument filter;
  JsonObject f = filter.to<JsonObject>();
  for (const char* key :
       {"lat", "lon", "true_heading", "mag_heading", "track", "dir", "gs",
        "tas", "ias", "alt_baro", "alt_geom", "seen_pos", "flight", "hex", "t",
        "category"}) {
    f[key] = true;
  }

  WiFiClientSecure client;
  client.setCACert(kPositionRootCa);
  client.setHandshakeTimeout(12);

  HTTPClient http;
  if (!http.begin(client, url)) {
    Serial.println("adsb: http.begin failed");
    return false;
  }

  // HTTPClient only records Transfer-Encoding in the collected headers when
  // it is asked for up front; _transferEncoding itself is private.
  static const char* kWantedHeaders[] = {"Transfer-Encoding"};
  http.collectHeaders(kWantedHeaders, 1);

  http.setTimeout(kRequestTimeoutMs);
  const unsigned long fetch_started_ms=millis();
  static unsigned long last_request_ms=0;
  while(last_request_ms && millis()-last_request_ms<1100){
    if(location::snapshot().revision!=request_center.revision){http.end();return false;}
    delay(20);
  }
  last_request_ms=millis();
  const int code = performGetWithPoll(http);
  if(location::snapshot().revision!=request_center.revision){http.end();client.stop();return false;}
  if (code != HTTP_CODE_OK) {
    Serial.printf("adsb: HTTP %d\n", code);
    http.end();
    return false;
  }

  WiFiClient* stream = http.getStreamPtr();
  if (stream == nullptr) {
    Serial.println("adsb: no response stream");
    http.end();
    return false;
  }

  // On HTTP/1.1 the CDN answers with Transfer-Encoding: chunked, and
  // getStreamPtr() hands back the raw socket -- chunk sizes and all. BodyFramer
  // strips that framing back off.
  const services::http::BodyFraming framing =
      http.header("Transfer-Encoding").equalsIgnoreCase("chunked")
          ? services::http::BodyFraming::kChunked
          : services::http::BodyFraming::kIdentity;

  PollingSocketSource source(http,*stream,millis()+kRequestTimeoutMs,request_center.revision);
  BodyReader body(source, framing, http.getSize());
  services::json::Cursor<BodyReader> cursor(body);
  Aircraft parsed[kMaxAircraft];
  static TrailFix parsed_trails[kMaxTrailAircraft];
  size_t n = 0,nt=0;
  unsigned total = 0;
  OtherAirlineCounts airliners{};
  JsonDocument doc;
  if (!cursor.seekArray("ac")) {
    Serial.println("adsb: missing aircraft array");
    http.end();
    return false;
  }
  auto keepPlane = [&](JsonObject plane) {
      if (!plane["lat"].is<float>() || !plane["lon"].is<float>()) {
        return;
      }
      float pressure_ft=0.0f;
      const bool has_baro=readJsonFloat(plane,"alt_baro",&pressure_ft);
      // GNSS alt_geom is WGS84 ellipsoid height, not MSL: don't silently use it as AGL.
      const float altitude_ft=has_baro ? agl::estimateFeet(hub_index,plane["lat"].as<float>(),
                         plane["lon"].as<float>(),pressure_ft,weather::qnh(hub_index)) : NAN;
      const bool has_altitude=has_baro && std::isfinite(altitude_ft);
      const char* flight = plane["flight"] | "";
      const auto trail_override=trailAltitudeOverride(isOnGround(plane),altitude_ft,
                         has_baro?agl::correctedMslFeet(pressure_ft,weather::qnh(hub_index)):NAN);
      const bool arrival_blue=trail_override==AltitudeTrend::Descending;
      const bool departure_green=trail_override==AltitudeTrend::Climbing;

      const bool target=showUnitedMainline(flight,isOnGround(plane),has_altitude,
                                altitude_ft,config::kAdsbMinimumAltitudeFt,config::kAdsbMaximumAltitudeFt);
      const bool trail=showAirlineTrail(flight,plane["t"]|"",isOnGround(plane),has_altitude,
                                altitude_ft,config::kAdsbMinimumAltitudeFt,config::kAdsbMaximumAltitudeFt);
      const float seen=plane["seen_pos"]|0.0f;
      const uint32_t fix_ms=millis()-static_cast<uint32_t>(std::max(0.0f,std::min(30.0f,seen))*1000);
      const char* hex=plane["hex"]|"";
      const double dy=(plane["lat"].as<double>()-hubs::kHubs[hub_index].lat)*111.195;
      const double dx=(plane["lon"].as<double>()-hubs::kHubs[hub_index].lon)*111.195*
                       std::cos(hubs::kHubs[hub_index].lat*0.0174532925199433);
      bool other=false;AltitudeTrend other_trend=AltitudeTrend::Unknown;
      if(!target && seen>=0 && seen<=30 && dx*dx+dy*dy<=92.6*92.6 &&
         countAirliner(plane["t"]|"",isOnGround(plane),has_altitude,altitude_ft,
                       config::kAdsbMinimumAltitudeFt,config::kAdsbMaximumAltitudeFt)){
        AltitudeTrend trend=AltitudeTrend::Unknown;
        char* end=nullptr;const uint32_t id=std::strtoul(hex,&end,16);
        if(std::strlen(hex)==6 && end && !*end)
          trend=s_other_trends.report(id,pressure_ft,fix_ms);
        airliners.add(trend);other=true;other_trend=trend;
      }

      if(trail && nt<kMaxTrailAircraft && std::strlen(hex)==6){
        parsed_trails[nt++]=makeTrailFix(hub_index,plane["lat"].as<float>(),plane["lon"].as<float>(),altitude_ft,fix_ms,hex,target);
        parsed_trails[nt-1].hex|=static_cast<uint32_t>(trail_override)<<25;
      }
      if(!target && !other)return;
      size_t slot=n;
      if(n>=kMaxAircraft){
        if(!target)return;
        for(slot=0;slot<n;++slot)if(parsed[slot].is_other_airline)break;
        if(slot==n)return; // United has priority over OA in the bounded target buffer.
      }else ++n;
      parsed[slot]=Aircraft{};
      parsed[slot].is_other_airline=other;
      parsed[slot].trend=other_trend;

      parsed[slot].arrival_blue=arrival_blue;
      parsed[slot].departure_green=departure_green;
      parsed[slot].lat = plane["lat"].as<float>();
      parsed[slot].lon = plane["lon"].as<float>();
      parsed[slot].nose_deg = pickNoseHeading(plane);
      parsed[slot].track_deg = pickTrackHeading(plane);
      parsed[slot].gs_knots = pickGroundSpeed(plane);
      parsed[slot].altitude_ft = altitude_ft;
      parsed[slot].trend_altitude_ft = pressure_ft;
      parsed[slot].altitude_source = has_baro ? 1 : 2;

      // seen_pos: seconds since this position was measured. Use it as the
      // dead-reckoning age offset, capped so a very stale fix isn't flung far.
      float seen_pos = 0.0f;
      readJsonFloat(plane, "seen_pos", &seen_pos);
      if (seen_pos < 0.0f) seen_pos = 0.0f;
      if (seen_pos > 30.0f) seen_pos = 30.0f;
      parsed[slot].pos_age_ms = static_cast<uint32_t>(seen_pos * 1000.0f);

      parsed[slot].direction = routes::Direction::Unknown;
      copyJsonStringTrimmed(plane, "hex", parsed[slot].hex, sizeof(parsed[slot].hex));
      fillTagFields(&parsed[slot], plane);
      snprintf(parsed[slot].alt,sizeof(parsed[slot].alt),"%d AGL",static_cast<int>(lroundf(altitude_ft)));

  };
  if (cursor.skipWhitespace() != ']') {
    for (;;) {
      if (cursor.skipWhitespace() != '{') {
        Serial.println("adsb: incomplete aircraft array");
        http.end();
        return false;
      }
      const auto err = deserializeJson(doc,cursor,DeserializationOption::Filter(filter));
      if (err) {
        if(location::snapshot().revision!=request_center.revision){http.end();client.stop();return false;}
        char tls_message[96]={};
        const int tls_code=client.lastError(tls_message,sizeof(tls_message));
        Serial.printf("adsb %s: parse %s after %lu ms; TLS %d %s; heap %u, largest %u\n",
                      hubs::kHubs[hub_index].code,err.c_str(),millis()-fetch_started_ms,
                      tls_code,tls_message,ESP.getFreeHeap(),ESP.getMaxAllocHeap());
        http.end();
        return false;
      }
      ++total;
      keepPlane(doc.as<JsonObject>());
      doc.clear();
      const int delimiter = cursor.skipWhitespace();
      cursor.read();
      if (delimiter == ']') break;
      if (delimiter != ',') {
        Serial.println("adsb: invalid aircraft delimiter");
        http.end();
        return false;
      }
    }
  } else {
    cursor.read();
  }
  body.drain();
  http.end();
  // Release HTTP/1.1 keep-alive and TLS buffers after each update.
  client.stop();
  if (body.framingError() || body.truncated()) {
    Serial.println("adsb: incomplete HTTP body");
    return false;
  }
  doc.clear();
  filter.clear();
  const uint32_t report_ms=millis();
  if(s_mutex)xSemaphoreTake(s_mutex,portMAX_DELAY);
  s_airliners[hub_index]=airliners;s_airliner_stamp[hub_index]=report_ms;
  if(s_mutex)xSemaphoreGive(s_mutex);
  trail_store::append(hub_index,parsed_trails,nt,report_ms);
  if(request_center.hub_index==hub_index)publish(parsed,n,parsed_trails,nt,hub_index,report_ms,request_center.revision);
  trail_store::cacheTargets(hub_index,parsed,n,report_ms);
  unsigned united_targets=0;for(size_t i=0;i<n;++i)united_targets+=!parsed[i].is_other_airline;
  Serial.printf("adsb.fi hub %s: %u selected-airline targets / %u selected-airline trail fixes (from %u)\n",
                hubs::kHubs[hub_index].code,united_targets,static_cast<unsigned>(nt),total);
  Serial.printf("OA %s: %u descending / %u climbing / %u unknown\n",hubs::kHubs[hub_index].code,airliners.descending,airliners.climbing,airliners.unknown);
  return true;
}

}  // namespace services::adsb
