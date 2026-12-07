# R4.13 printing packages

Both ZIPs include the same shared R4.13 housing, fit tests and optional fit variants, plus seven selectable bases: **UA, DL, AA, WN, B6, AS and Blank**. Each includes seven complete-plate 3MF choices, individual STL/3MF files, assembly/print guidance, parts, wiring and the general user pamphlet. Choose one base per radar.

| Package | Download | Printer setup |
|---|---|---|
| Elegoo Centauri Carbon | [All-airline ZIP](https://raw.githubusercontent.com/Bones1982/ESP32-Plane-Radar/main/3d-printing/downloads/Desktop-radar-R413-All-Airlines-Centauri-Carbon.zip) | Supplied Centauri Carbon 0.4 mm / PLA preset retained |
| Generic Bambu Studio | [All-airline ZIP](https://raw.githubusercontent.com/Bones1982/ESP32-Plane-Radar/main/3d-printing/downloads/Desktop-radar-R413-All-Airlines-Bambu-Studio.zip) | Geometry imports only; choose your printer, nozzle, plate and filament |

The Bambu package contains no Elegoo/Klipper machine settings or machine start/end code. Apply the included print-settings guide and arrange/split plates to suit your bed. Do not scale the models down to fit. No ready-to-run G-code is included in either archive.

## Checks and limitations

The five new airline bases and blank share the supplied United base's dock geometry below the branding. Geometry checks confirm closed, single-solid meshes. All 14 complete-plate projects loaded with seven manifold objects each in ElegooSlicer 2.4.2. One Delta complete plate was sliced successfully using the Centauri preset. Bambu Studio itself was not available for an application-specific import test. New logo variants have not been physically test-printed; inspect fine-lettering toolpaths and print fit coupons first.

The user-supplied R4.13 package is the source for common housing and the original United base. See SOURCE-NOTES.md inside each ZIP for provenance and airline-logo references. The firmware MIT license is not a blanket license for models or airline marks; initial CAD-source/license history remains to be documented.

[Geometry checks](Geometry-checks.json) · [Import checks](Project-import-checks.json)

**For additional airlines, contact Brett Bonner.**

Both ZIPs now include the separate, full wiring and case assembly PDFs in Instructions/, along with confirmed-fit and untested screen references.
