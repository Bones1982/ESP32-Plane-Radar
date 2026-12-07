# Latest public update

- Public05: strengthen day-mode lake/ocean fill after display color quantization, and distinguish shoreline and river data so rivers can use softer strokes. Night map colors and traffic behavior are retained. Regenerate all 34 map centers from the existing Natural Earth source files.

- Public04: add saved day/night palettes. A fresh three-second hold on the key toggles mode on release; a continuous ten-second hold retains Wi-Fi reset. Day mode uses a light map, stronger blue/gold and dark unknown targets, with trails fading toward the light background. Splash screens and traffic rules are unchanged.

- Add **Update Software** links on the setup home page and Wi-Fi form. They open the public Windows/Mac USB guide; firmware upload routes remain disabled.

- One firmware for all six airline choices; the saved selection controls the startup logo.
- Triple-click opens airline selection. Single-click browses, double-click saves/restarts, triple-click cancels. Hold three seconds for the color key.
- Add general trifold with repository link/QR and contact note; publish Centauri Carbon and generic Bambu Studio ZIPs with all airline bases plus blank.
- Clarify the exact SuperMini required by the printed housing, separately from possible firmware compatibility with other boards.
- Stream filtered METAR JSON rather than allocating the full multi-airport response on the C3.

# Changes from the original radar

## Public airline version — public01

- Remove personal Christmas artwork and greeting.
- Add saved UA/DL/AA/WN/B6/AS mainline focus, counter/flight-label codes and approved airline-specific airport cycles.
- Add maps and 2-km terrain grids for 34 unique centers, including Alaska, Hawaii and Puerto Rico; correct METAR station identifiers for ANC/HNL/SJU.
- Retain 50-NM view, selected-airline trails, optional OA markers/counts, trend coloring, collision-aware labels and physical controls from the personal bb48 development line.
- Add user guide, FAQ, parts, wiring diagram and dedicated printing/photo folders.
- Keep Wi-Fi provisioning local-only and firmware uploads USB-only.

## Repository cleanup

- Remove the unused adsbdb route lookup, route certificates and route-direction fields. Position tracking continues to use adsb.fi.
- Remove superseded departure-history overrides, altitude-gradient coloring and the ORD-only water map. Current trend rules and all-airport water maps remain active.
- Rename the active METAR service to `airport_pressure`: it supplies QNH for altitude correction, not a weather display.
- Remove the obsolete upstream-patch export script; Git history and the original baseline remain the source of comparison.
- Run the fixed-50-NM regression check in the normal host test suite.

## Active implementation

- `src/main.cpp`: startup, physical controls and selected-airport fetch scheduling.
- `src/services/adsb_client.cpp`: bounded position parsing, selected-airline targets and OA counts.
- `src/services/airport_pressure.cpp`: airport QNH correction, with standard-pressure fallback.
- `include/services/agl.h` and `src/data/hub_terrain_data.cpp`: estimated height above terrain.
- `include/services/altitude_trend.h` and `trail_altitude_rule.h`: current color rules.
- `src/services/trail_store.cpp` and `include/ui/trail_history.h`: bounded history and session caches.
- `src/ui/radar_display.cpp`: maps, targets, trails, counters and labels.
- `src/services/wifi_setup.cpp`: initial provisioning and physical credential reset.

The personal bb48 firmware is maintained separately. Its Christmas startup screens are not part of this public firmware. Original source attribution and licenses are retained; see UPSTREAM.md.
