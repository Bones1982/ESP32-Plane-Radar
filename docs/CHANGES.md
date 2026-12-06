# Latest public update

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

## Historical personal development (bb48 baseline)

# Changes from MatixYo v1.1.5

Custom features requested by Brett Bonner, developed with AI assistance, November–December 2026. This lists the final behavior rather than every abandoned experiment. The current implementation is `bb48-wifi-only-setup`.

| Area | Upstream baseline | Brett Bonner edition |
|---|---|---|
| Location/range | Configurable center; several km presets | Seven United hubs; ORD default; fixed 50 NM |
| Controls | Tap changes range; 3s hold resets Wi-Fi | Hub cycle; OA toggle; key; 3s key / 10s reset |
| Aircraft | General ADS-B aircraft view | United mainline primary; optional small directional OA arrows |
| Labels | Callsign/type/altitude block | Compact UA flight number; max10 visible targets; collision-aware placement/leader lines |
| Trails | Heading/speed vector | Up to30-minute fading history; whole-line altitude/trend colors; last color retained through missing updates |
| Trend | No20-reading vote | Two changes in20 readings, majority; latest-change tie break |
| Altitude | Feed altitude | Terrain/QNH estimate of AGL; pressure altitude retained for trend |
| Map | Radar grid/runway overlay | Fewer grid lines; offline shoreline/water maps at50NM |
| Fetching | Basic position updates | Streamed bounded parsing, verified HTTPS, single selected hub, request spacing |
| Counters | NoUA/OA trend rows | Separate totals and blue/gold/white counts |
| Freshness | No shared warning scheme | Preserve colors; yellow30s/red>60s ring and age badge |
| Startup | Wi-Fi then radar | Nativity, separate United logo, startup key collecting data |
| Security | Local web setup remains available | Close portal after connection; block browser upload routes; USB-only firmware updates |
| Sharing | Upstream README/license | Original-source links in code/boot log, retained notices, change record and housing publication notes |

## Implementation map

- `src/main.cpp`: startup, controls, selected-hub fetch scheduling and boot credits.
- `include/project_info.h`: upstream URLs, exact baseline, version and modification credit.
- `src/services/adsb_client.cpp`: bounded feed parser, United/OA selection and shared snapshots.
- `include/services/altitude_trend.h`, `other_airline_trends.h`, `trail_altitude_rule.h`: current color rules.
- `src/services/trail_store.cpp`, `include/ui/trail_history.h`: bounded rolling trail history and current-session hub caches.
- `src/services/hub_weather.cpp`, `include/services/agl.h`, `src/data/hub_terrain_data.cpp`: pressure/terrain approximation.
- `src/ui/radar_display.cpp`, `include/ui/label_layout.h`: display composition and non-overlapping label placement.
- `src/services/wifi_setup.cpp`: setup-only web access, first-match upload route denial and physical reset.
- `tests/`: native checks for parsing, trend, trail, cache, labels, range and button policies.

Earlier route-lookup and departure-history helpers remain in the source as experiments, but the current feed client does not call those route services or use45-minute override history. The current color rules are documented in the root README.

## bb48: Wi-Fi-only setup

Removed latitude/longitude, miles/km and airport-overlay fields. Setup now asks only for network/password; static-IP/DNS fields are hidden. Preset hubs/50NM remain automatic, and the runway overlay is enabled regardless of an old saved checkbox value. Existing Wi-Fi credentials are preserved by app updates. Local setup-only/USB-only security behavior is retained.
