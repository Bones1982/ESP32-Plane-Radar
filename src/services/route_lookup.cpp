#include "services/route_lookup.h"
#include "services/route_root_ca.h"
#include <Arduino.h>
#include <ArduinoJson.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>
#include <ctime>
#include <cstring>

namespace services::routes {
namespace {
constexpr unsigned long kKnownTtlMs = 15UL * 60 * 1000;
constexpr unsigned long kUnknownTtlMs = 5UL * 60 * 1000;
constexpr unsigned long kFailureTtlMs = 60UL * 1000;
struct Entry {
  char flight[9] = {};
  char hex[7] = {};
  Direction direction = Direction::Unknown;
  unsigned long fetched = 0;
  unsigned long ttl = 0;
  unsigned long last_used = 0;
};
Entry cache[128];
unsigned long backoff_at = 0;
bool backoff = false;

Entry* entryFor(const adsb::Aircraft& a) {
  Entry* slot = &cache[0];
  unsigned long oldest_age = 0;
  for (auto& e : cache) {
    if (strcmp(e.flight,a.callsign)==0 && strcmp(e.hex,a.hex)==0) return &e;
    const unsigned long age = millis()-e.last_used;
    if (e.flight[0]=='\0') { slot = &e; oldest_age = ~0UL; }
    else if (oldest_age != ~0UL && age >= oldest_age) { slot=&e; oldest_age=age; }
  }
  *slot = Entry{};
  strncpy(slot->flight,a.callsign,sizeof(slot->flight)-1);
  strncpy(slot->hex,a.hex,sizeof(slot->hex)-1);
  return slot;
}

Direction lookup(const adsb::Aircraft& aircraft, unsigned long* ttl) {
  const char* flight = aircraft.callsign;
  *ttl = kFailureTtlMs;
  for (const char* p=flight; *p; ++p) {
    if (!((*p>='A' && *p<='Z') || (*p>='0' && *p<='9'))) return Direction::Unknown;
  }
  // A valid clock is required for TLS certificate validity checks.
  if (time(nullptr) < 1700000000) return Direction::Unknown;
  WiFiClientSecure client;
  client.setCACert(kRouteRootCa);
  client.setHandshakeTimeout(12);
  HTTPClient http;
  http.setConnectTimeout(5000);
  http.setTimeout(5000);
  http.useHTTP10(false);
  http.setReuse(false);
  String url = "https://api.adsb.lol/api/0/route/";
  url += flight;
  url += "/"; url += String(aircraft.lat, 6);
  url += "/"; url += String(aircraft.lon, 6);
  if (!http.begin(client,url)) return Direction::Unknown;
  http.addHeader("User-Agent","PlaneRadar-ORD-personal/adsblol");
  const int status = http.GET();
  if (status != HTTP_CODE_OK) {
    char tls_error[160] = {};
    client.lastError(tls_error, sizeof(tls_error));
    Serial.printf("route: %s HTTP %d; TLS %s; free heap %u; time %ld\n",
                  flight,status,tls_error,ESP.getFreeHeap(),static_cast<long>(time(nullptr)));
    *ttl = status == HTTP_CODE_NOT_FOUND ? kUnknownTtlMs : kFailureTtlMs;
    // A callsign-specific 500 or timeout must not stall unrelated flights.
    if (status == 429 || status == 503) { backoff=true; backoff_at=millis(); }
    http.end();
    return Direction::Unknown;
  }
  // Only small route responses are buffered, so HTTPClient can decode chunking.
  // Bound Content-Length before allocation; our route response is normally <1 KB.
  if (http.getSize() < 0 || http.getSize() > 8192) {
    Serial.printf("route: %s unsupported response size %d\n", flight, http.getSize());
    http.end(); return Direction::Unknown;
  }
  const String payload = http.getString();
  http.end();
  JsonDocument filter;
  filter["callsign"] = true;
  filter["plausible"] = true;
  filter["_airports"][0]["icao"] = true;
  JsonDocument doc;
  auto error = deserializeJson(doc,payload,DeserializationOption::Filter(filter));
  if (error) {
    Serial.printf("route: %s parse %s\n",flight,error.c_str());
    return Direction::Unknown;
  }
  const char* returned = doc["callsign"] | "";
  const bool plausible = doc["plausible"] | false;
  auto airports = doc["_airports"].as<JsonArray>();
  if (strcmp(returned,flight)!=0 || airports.size()<2 || airports.size()>16) {
    *ttl=kUnknownTtlMs;
    Serial.printf("route: %s no usable route (blue)\n",flight);
    return Direction::Unknown;
  }
  const char* codes[16];
  size_t count=0;
  for (JsonObject airport : airports) codes[count++]=airport["icao"] | "";
  const Direction result=classifyChain(codes,count,plausible);
  *ttl = result==Direction::Unknown ? kUnknownTtlMs : kKnownTtlMs;
  Serial.printf("route: %s plausible=%u chain=",flight,plausible?1:0);
  for(size_t i=0;i<count;++i) Serial.printf("%s%s",i?" -> ":"",codes[i]);
  const char* classification = result==Direction::Arrival ? "arrival green" :
      result==Direction::Departure ? "departure red" :
      result==Direction::Other ? "non-ORD hidden" :
      plausible ? "active leg unknown blue" : "implausible route blue";
  Serial.printf("; %s\n",classification);
  return result;
}
}

size_t filterOrdRoutes(adsb::Aircraft* aircraft, size_t count) {
  if (backoff && millis()-backoff_at >= kFailureTtlMs) backoff=false;
  unsigned lookups=0;
  size_t kept=0, arrivals=0, departures=0, pending=0;
  for (size_t i=0;i<count;++i) {
    auto& a=aircraft[i];
    Entry* e=entryFor(a);
    const bool fresh=e->ttl && millis()-e->fetched < e->ttl;
    if (!fresh && lookups<2 && !backoff && time(nullptr)>=1700000000) {
      e->direction=lookup(a,&e->ttl);
      e->fetched=millis();
      ++lookups;
    }
    e->last_used=millis();
    a.direction=(e->ttl && millis()-e->fetched<e->ttl) ? e->direction : Direction::Unknown;
    if (a.direction==Direction::Unknown) ++pending;
    if (!visible(a.direction)) continue;
    if (a.direction==Direction::Arrival) ++arrivals;
    else if (a.direction==Direction::Departure) ++departures;
    if (kept != i) aircraft[kept]=a;
    ++kept;
  }
  Serial.printf("ORD routes: %u arrivals green, %u departures red, %u unknown blue (of %u UAL)\n",
    static_cast<unsigned>(arrivals),static_cast<unsigned>(departures),
    static_cast<unsigned>(pending),static_cast<unsigned>(count));
  return kept;
}
} // namespace services::routes
