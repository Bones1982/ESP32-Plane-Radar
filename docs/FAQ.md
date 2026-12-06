# Troubleshooting and FAQ

**Blank/unlit screen:** unplug USB, check the 3V3/GND and seven signal connections against [wiring](../hardware/WIRING.md), and check that headers are soldered and leads fully seated. A successful firmware upload does not prove the display is wired correctly. Do not short pins or rewire while powered.

**Wi-Fi setup never finishes:** use 2.4 GHz Wi-Fi and check the password. Networks requiring a web sign-in are not supported. Hold BOOT ten seconds to retry setup. Firmware updates normally preserve saved Wi-Fi.

**No settings at the router-assigned IP:** expected. Setup is available through the device setup access point, not an always-on LAN portal.

**No aircraft:** allow fresh reports to arrive, check the selected airline/airport and stale-data timer. Only mainline airline callsigns inside the view and altitude limits qualify. Regional/codeshare flights are not automatically included. Time synchronization alone does not prove the ADS-B feed is reachable.

**No trails after changing airports:** only the selected airport collects data. Previously visited airports can retain current-session history, but time spent elsewhere leaves gaps. A restart begins a new trail session.

**White targets or trails:** insufficient direction history or a nearly level aircraft can produce white. Target and trail rules differ; see the user guide. Blue/gold is not proof of an actual destination or origin.

**OA count seems unexpected:** it uses a curated ICAO airliner equipment allowlist, not a confirmed airline flight registry. Some business-configured aircraft can share an airliner type code. The selected mainline airline is excluded from OA.

**Coastline missing or simplified:** maps are offline, coarse Natural Earth boundaries. Small waterways and airport land reclamation may be omitted. Inland centers have less visible water.

**Changing airline:** triple-click to open the selector, single-click to browse and double-click to save/restart. Triple-click cancels. Holding BOOT three seconds still shows the color key. The Wi-Fi setup field is another way to choose the airline.

**USB upload fails:** use a data-capable cable, confirm the board port and follow [build/upload](BUILD.md). Never flash an app-only image at address zero.
