// Owns the selected airport center and a revision number used to reject results from a previous selection.
#pragma once
#include <cstdint>

namespace services::location {

/** Load saved lat/lon from NVS, or use config defaults. Call once before WiFi setup. */
void init();
struct Center {double lat,lon;uint32_t revision;uint8_t hub_index;};
/** Coherent center snapshot for background fetches. */
Center snapshot();
/** Change hubs for this session without rewriting saved Wi-Fi/location settings. */
void selectHub(uint8_t index);
const char* hubCode();

/** Factory defaults when nothing is stored (also used for portal field prefill). */
double lat();
double lon();

/** Parse portal strings, validate, persist to NVS, update runtime values. */
bool saveFromStrings(const char* lat_str, const char* lon_str);

/** Clear stored coordinates (e.g. with WiFi credential reset). */
void clear();

}  // namespace services::location
