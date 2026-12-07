// Applies airborne, altitude and selected-airline visibility rules.
#pragma once
#include <cmath>
#include <cctype>
#include <cstring>
#include "services/airline_focus.h"
namespace services::adsb {
// Selected mainline airline uses ICAO callsigns; display labels use IATA codes.
// Historical function name retained for compatibility with bb48 tests.
inline bool showUnitedMainline(const char* flight, bool on_ground,
                              bool has_altitude, float altitude_ft,
                              int minimum_ft, int maximum_ft = 30000) {
  if (on_ground || !has_altitude || !std::isfinite(altitude_ft) ||
      altitude_ft < minimum_ft || altitude_ft > maximum_ft || flight == nullptr) return false;
  return services::focus::matches(flight);
}
}  // namespace services::adsb
