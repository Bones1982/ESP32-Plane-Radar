# Printable user guide

[Airline Radar trifold PDF](Airline-Radar-Trifold.pdf) covers the public six-airline firmware. It has two US Letter landscape pages and a repository QR code. Updated December 7, 2026: saved day/night mode, long-press instructions, filled day-mode water maps, and the setup-page Update Software link.

Editable generator: ../source/build_trifold.py. Requires reportlab and pypdf. From the repository root, regenerate with:

```sh
python3 docs/source/build_trifold.py --output docs/printable/Airline-Radar-Trifold.pdf
```

## Assembly documents

- [Electronics wiring guide](Airline-Radar-Wiring-Guide.pdf): five pages, including confirmed hardware photos, untested alternatives, seven-wire diagram, connection sequence and bench test.
- [Printed-case assembly guide](Airline-Radar-Case-Assembly-Guide.pdf): seven pages, model illustrations, part identification, fit checks, all thirteen screws, screen pads, BOOT alignment, routing and closure.
