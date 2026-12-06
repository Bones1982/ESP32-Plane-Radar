# Provenance

## Original radar application

- Author/project: MatixYo, https://github.com/MatixYo/ESP32-Plane-Radar
- Baseline: v1.1.5, commit `139a3ac7d173d0f1a03ac66d121e2dc8aba35718`.
- Public fork: https://github.com/Bones1982/ESP32-Plane-Radar . Original history is retained; upstream remains MatixYo/ESP32-Plane-Radar.
- Original MIT text: [LICENSE-MatixYo](upstream/LICENSE-MatixYo). Original README: [README-v1.1.5.md](upstream/README-v1.1.5.md).
- The fork commit history and docs/CHANGES.md document changes from the original baseline. Use GitHub Compare or `git diff 139a3ac7d173d0f1a03ac66d121e2dc8aba35718..main` for the exact source changes.

## Dependencies

| Component | Pinned version | Original project |
|---|---|---|
| WiFiManager | 2.0.17 | https://github.com/tzapu/WiFiManager |
| LovyanGFX | 1.2.7 | https://github.com/lovyan03/LovyanGFX |
| ArduinoJson | 7.4.2 | https://github.com/bblanchon/ArduinoJson |
| PlatformIO Espressif32 platform | 6.5.0 | https://github.com/platformio/platform-espressif32 |

Copied dependency notices are in `licenses/`; the platform also brings Espressif/Arduino components with their own licenses. These are not reauthored by this fork.

## Data and artwork

- Flight positions: https://opendata.adsb.fi/ . Use is subject to the provider's terms/rate limits.
- Airport pressure reports: https://aviationweather.gov/data/api/ . Time: pool.ntp.org and time.cloudflare.com.
- Airports/runways: https://github.com/davidmegginson/ourairports-data . Upstream generator is retained.
- Water boundaries: Natural Earth 10m datasets, https://www.naturalearthdata.com/ . Source geometry is converted to offline display spans.
- Terrain: Mapzen/Tilezen Terrarium tiles, https://registry.opendata.aws/terrain-tiles/ . Preserve source attribution guidance at https://github.com/tilezen/joerd/blob/master/docs/attribution.md ; generated headers identify the accessed dataset/date.
- Embedded smooth font: inherited `data/ui_font.vlw`, identified upstream as Noto Sans Bold from TFT_eSPI examples. The Noto Sans SIL Open Font License notice is included in `licenses/NotoSans-OFL.txt`.
- United globe: Simple Icons v13 asset, https://cdn.jsdelivr.net/npm/simple-icons@13/icons/unitedairlines.svg . Simple Icons distributes its icon collection under CC0; the notice is included in `licenses/SimpleIcons-LICENSE.md`. Airline trademark rights are separate. United branding is not Brett's design and no airline affiliation/endorsement is claimed.
- Other airline startup marks: SVG references and source-page links are in `data/logos/SOURCES.md`; generated RGB332 spans are in `include/data/airline_splashes.h`. Airline marks remain subject to their owners' rights.
- Personal Christmas artwork and greeting are excluded from this public fork.

Firmware MIT notices do not assign a blanket license to logos, datasets, fonts or housing files.
