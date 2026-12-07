// Defines the fixed 50-NM display and the slightly larger position-fetch boundary.
#include "ui/radar_range.h"

#include "ui/radar_theme.h"

#include <cstdio>

namespace ui::radar {

const RangePreset& rangeCurrent() { return kRangePresets[kDefaultRangeIndex]; }

float fetchRadiusKm() {
  const float outer_km = rangeCurrent().outer_km;
  const float screen_r_px =
      static_cast<float>(kCenterX - kBeyondRingScreenMarginPx);
  return outer_km * (screen_r_px / static_cast<float>(kGridOuterRadius));
}

bool showRunways() { return true; }

void formatCurrentRing3Label(char* buf, size_t len) {
  snprintf(buf,len,"50 NM");
}

}  // namespace ui::radar
