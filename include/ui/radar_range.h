#pragma once

#include <cstddef>
#include <cstdint>

namespace ui::radar {

/** Mile-based outer-radius presets; internal geometry uses kilometers. */
struct RangePreset {
  /** Distance shown on ring 3 (¾ of outer radius), always stored in km. */
  float ring3_km;
  float outer_km;
  /** New mile presets label their actual outer radius. */
  bool label_at_outer;
};

constexpr float kRing3ToOuterKm = 4.0f / 3.0f;

constexpr RangePreset kRangePresets[] = {
    // Retained for later: uncomment to restore the 30-mile view.
    // {30.0f * 1.609344f * 0.75f, 30.0f * 1.609344f, true},
    {50.0f * 1.852f * 0.75f, 50.0f * 1.852f, true},
};
constexpr uint8_t kDefaultRangeIndex = sizeof(kRangePresets)/sizeof(kRangePresets[0])-1;  // Start at 50 miles every boot.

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

/** Start at 50 miles and load saved units/airport overlay. Call once after boot. */
void rangeInit();
/** Advance the active range presets (currently 50 miles only). */
void rangeNext();
const RangePreset& rangeCurrent();
uint8_t rangeIndex();
/** ADSB fetch radius (km): scaled to screen edge so beyond-ring dots have data. */
float fetchRadiusKm();

bool useMiles();
bool showRunways();
/** WiFi portal checkbox: "T" = miles, otherwise km. */
void saveMilesFromPortal(const char* checkbox_value);
void saveRunwaysFromPortal(const char* checkbox_value);
void formatRing3Label(char* buf, size_t len, float ring3_km, bool use_miles);
void formatCurrentRing3Label(char* buf, size_t len);
/** Reset distance units to the profile default (e.g. with WiFi credential wipe). */
void unitsReset();

}  // namespace ui::radar
