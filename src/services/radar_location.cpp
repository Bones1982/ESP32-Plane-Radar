// Owns the selected airport center and a revision number used to reject results from a previous selection.
#include "services/radar_location.h"

#include <Preferences.h>
#include <cstdlib>
#include <cstring>

#include "config.h"
#include "services/united_hubs.h"
#include <freertos/FreeRTOS.h>

namespace services::location {

namespace {

constexpr char kPrefsNamespace[] = "radar";
constexpr char kKeyLat[] = "lat";
constexpr char kKeyLon[] = "lon";

portMUX_TYPE s_center_mux = portMUX_INITIALIZER_UNLOCKED;
uint32_t s_revision=0;
uint8_t s_hub_index=0;
double s_lat = config::kDefaultRadarLat;
double s_lon = config::kDefaultRadarLon;

bool parseCoord(const char* text, double* out) {
  if (text == nullptr || text[0] == '\0') {
    return false;
  }
  char* end = nullptr;
  const double v = strtod(text, &end);
  if (end == text || (end != nullptr && *end != '\0')) {
    return false;
  }
  *out = v;
  return true;
}

bool validLatLon(double lat, double lon) {
  return lat >= -90.0 && lat <= 90.0 && lon >= -180.0 && lon <= 180.0;
}

void updateRuntime(double lat,double lon,uint8_t hub) {
  portENTER_CRITICAL(&s_center_mux);
  s_lat=lat;s_lon=lon;s_hub_index=hub;++s_revision;
  portEXIT_CRITICAL(&s_center_mux);
}

void persist(double lat, double lon) {
  Preferences prefs;
  prefs.begin(kPrefsNamespace, false);
  prefs.putDouble(kKeyLat, lat);
  prefs.putDouble(kKeyLon, lon);
  prefs.end();
  updateRuntime(lat,lon,s_hub_index);
}

}  // namespace

void init() {
  Preferences prefs;
  prefs.begin(kPrefsNamespace, true);
  if (prefs.isKey(kKeyLat) && prefs.isKey(kKeyLon)) {
    const double lat = prefs.getDouble(kKeyLat, config::kDefaultRadarLat);
    const double lon = prefs.getDouble(kKeyLon, config::kDefaultRadarLon);
    if (validLatLon(lat, lon)) {
      updateRuntime(lat,lon,0);
    }
  }
  prefs.end();
}

Center snapshot() {
  portENTER_CRITICAL(&s_center_mux);
  Center result{s_lat,s_lon,s_revision,s_hub_index};
  portEXIT_CRITICAL(&s_center_mux);
  return result;
}
double lat() { return snapshot().lat; }
double lon() { return snapshot().lon; }
void selectHub(uint8_t index) {
  if(index>=hubs::kHubCount)return;
  const auto& hub=hubs::kHubs[index];
  updateRuntime(hub.lat,hub.lon,index);
}
const char* hubCode() {return hubs::kHubs[snapshot().hub_index].code;}

bool saveFromStrings(const char* lat_str, const char* lon_str) {
  double lat = 0.0;
  double lon = 0.0;
  if (!parseCoord(lat_str, &lat) || !parseCoord(lon_str, &lon)) {
    return false;
  }
  if (!validLatLon(lat, lon)) {
    return false;
  }
  persist(lat, lon);
  Serial.printf("Radar location saved: %.6f, %.6f\n", lat, lon);
  return true;
}

void clear() {
  Preferences prefs;
  prefs.begin(kPrefsNamespace, false);
  prefs.remove(kKeyLat);
  prefs.remove(kKeyLon);
  prefs.end();
  updateRuntime(config::kDefaultRadarLat,config::kDefaultRadarLon,0);
}

}  // namespace services::location
