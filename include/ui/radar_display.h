// Composes the radar, water map, trails, directional targets, collision-aware labels and legend.
#pragma once

namespace ui {

/** Draw the static sonar/radar grid (black disc, green overlay, labels). */
void radarDisplayDraw();
void radarDisplayUnitedSplash();
void radarDisplayAirlinePickerShow(unsigned candidate);
void radarDisplayAirlinePickerHide();
bool radarDisplayLegendVisible();
void radarDisplayToggleLegend();
/** Toggle and persist the day/night palette; does not change flight data. */
void radarDisplayToggleDayMode();
bool radarDisplayMarkersVisible();
void radarDisplayToggleMarkers();

/** Redraw aircraft only (blits cached grid; no full-screen clear). */
void radarDisplayRefreshAircraft();

}  // namespace ui
