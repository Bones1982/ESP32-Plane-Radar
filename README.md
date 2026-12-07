# Airline Radar

<p align="center">
  <img src="photos/finished-device/United-Flight-Tracker.gif" alt="Assembled Airline Radar displaying live aircraft near San Francisco" width="620">
</p>

*The assembled radar in action, shown with the United-branded base.*

An ESP32-C3 flight radar for a 1.28-inch round GC9A01 display, customized by Brett Bonner from [MatixYo/ESP32-Plane-Radar](https://github.com/MatixYo/ESP32-Plane-Radar).

Choose United, Delta, American, Southwest, JetBlue or Alaska. The radar shows the selected airline’s mainline aircraft and 30-minute trails within a fixed **50 nautical mile** view. Other-airliner counts remain visible; double-click to show their smaller directional markers. This is a hobby display, not a navigation or air-traffic-control instrument.

## Start here

- [Printable trifold user guide (PDF)](docs/printable/Airline-Radar-Trifold.pdf)
- [Setup and controls](docs/USER-GUIDE.md)
- [Airlines and airport cycles](docs/AIRPORTS.md)
- [Parts list](hardware/PARTS.md)
- [Full illustrated wiring guide (PDF)](docs/printable/Airline-Radar-Wiring-Guide.pdf)
- [Full illustrated case assembly guide (PDF)](docs/printable/Airline-Radar-Case-Assembly-Guide.pdf)
- [Wiring reference](hardware/WIRING.md)
- [3D printing packages: Centauri Carbon / Bambu Studio](3d-printing/README.md)
- [Printable assembly instructions](3d-printing/instructions/ASSEMBLY.md)
- [Troubleshooting](docs/FAQ.md)
- [Photos](photos/README.md)
- [Build and USB upload](docs/BUILD.md)

## What is included

- Six selectable airline focuses: **UA, DL, AA, WN, B6, AS**. Mainline ICAO callsigns identify the airline; regional codeshares are not inferred.
- Airline-specific airport cycles, starting at the flagship/corporate airport and proceeding eastward with a western wrap.
- Offline water/shoreline maps and approximate 2-km terrain grids for all 34 unique airport centers.
- Estimated AGL filters, blue/gold/white target trends, whole-trail coloring and age fading.
- Non-overlapping selected-airline flight-number labels when there are at most ten displayed targets; labels may be omitted when no safe placement exists.
- Wi-Fi setup plus saved airline selection. No Christmas screen.
- Selected-airline logo at startup; triple-click airline selection, three-second hold for the key, and yellow/red stale-data indications.

Only the selected airport is polled. Other airports do not collect data in the background. Source is provided here; no hardware validation or downloadable release binary is claimed for this new public version yet.

## Repository layout

| Folder | Contents |
|---|---|
| `src/`, `include/`, `data/`, `partitions/` | Firmware and embedded datasets |
| `docs/` | User guide, FAQ, development and provenance |
| `hardware/` | Parts, wiring diagram and assembly references |
| `3d-printing/` | Printing ZIPs, assembly instructions and reserved model/CAD folders |
| `photos/` | Reserved finished-device, assembly and wiring photographs |
| `scripts/`, `tests/` | Data generation, packaging and host checks |
| `licenses/` | Third-party license notices |

## Credit and licensing

The fork preserves the original project history and MIT notice. Original baseline: v1.1.5 (`139a3ac7d173d0f1a03ac66d121e2dc8aba35718`). WiFiManager, LovyanGFX and ArduinoJson remain separate dependencies. See [upstream and data credits](docs/UPSTREAM.md), [changes](docs/CHANGES.md), [security](docs/SECURITY.md) and [LICENSE](LICENSE).

Airline names and marks belong to their respective owners; this project is not affiliated with or endorsed by an airline. The firmware MIT license does not license third-party trademarks or future housing designs. Private Wi-Fi credentials, device backups, home photographs and personal Christmas firmware are excluded.

**For additional airlines, contact Brett Bonner.**
