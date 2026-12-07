// Defines the fixed 50-NM display and the slightly larger position-fetch boundary.
#pragma once

#include <cstddef>
#include <cstdint>

namespace ui::radar {

/** Fixed nautical-mile range geometry; internal geometry uses kilometers. */
struct RangePreset {
  /** Distance shown on ring 3 (¾ of outer radius), always stored in km. */
  float ring3_km;
  float outer_km;
  /** The display label describes the outer radius. */
  bool label_at_outer;
};

constexpr float kRing3ToOuterKm = 4.0f / 3.0f;

constexpr RangePreset kRangePresets[] = {
    {50.0f * 1.852f * 0.75f, 50.0f * 1.852f, true},
};
constexpr uint8_t kDefaultRangeIndex = sizeof(kRangePresets)/sizeof(kRangePresets[0])-1;  // Fixed 50 nautical miles.

constexpr bool wideView(const RangePreset& preset) {
  return preset.outer_km >= 50.0f * 1.609344f;
}
constexpr bool showTagsForRange(const RangePreset& preset) {
  return !wideView(preset);
}
constexpr int airportLabelHeightForRange(const RangePreset& preset) {
  return wideView(preset) ? 8 : 14;
}
constexpr float labelDistanceKm(const RangePreset& preset) {
  return preset.label_at_outer ? preset.outer_km : preset.ring3_km;
}

constexpr size_t kRangePresetCount =
    sizeof(kRangePresets) / sizeof(kRangePresets[0]);

const RangePreset& rangeCurrent();
/** ADSB fetch radius (km): scaled to screen edge so beyond-ring dots have data. */
float fetchRadiusKm();

bool showRunways();
void formatCurrentRing3Label(char* buf, size_t len);
}  // namespace ui::radar
