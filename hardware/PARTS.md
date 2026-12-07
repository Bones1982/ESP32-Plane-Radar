# Parts for one radar (R4.13 housing)

## Required for the printed housing - check before buying

**Firmware compatibility and case compatibility are different.** Other ESP32-C3 boards may run the application, with appropriate wiring/configuration, but they do not fit the supplied printed case and mount.

The supplied R4.13 housing fits the **small rectangular ESP32-C3 SuperMini USB-C board pictured below** and a **separate 1.28-inch round GC9A01 display module**. A listing that merely says ESP32, ESP32-C3, SuperMini, or round display is not sufficient.

- Controller PCB: **22.5 x 18.0 mm**, about **23.8 mm overall including USB-C**, with the same USB/button/header arrangement as the fitted SuperMini.
- Display PCB: approximately **37.8 mm round**, 240 x 240 GC9A01, with the seven signal/power connections in the wiring guide.
- Use soldered **2.54 mm male headers** on both boards with **10 cm female-to-female** jumper leads. Compare actual header height, USB position, button locations and board outline; use the fit coupons.

![Required ESP32-C3 SuperMini form factor for the R4.13 printed case](images/required-c3-supermini.png)

Match this board layout, including both buttons beside USB-C and the header arrangement. A different C3 board can be electrically usable while mechanically incompatible.

### These pictured styles DO NOT fit this housing

These are incompatible examples supplied for the parts guide, not recommended alternatives. Their board outlines, built-in displays, connector positions or mounting arrangements differ. This statement concerns the supplied case; it is not a claim that every pictured board is incapable of running other firmware.

| Incompatible style | Why it is not the required part |
|---|---|
| Larger ESP32 development board | Does not fit the SuperMini controller pocket |
| Larger dual-USB development board | Different outline, ports, header rows and buttons |
| Controller with integrated OLED | Different assembly and screen; not the separate round GC9A01 module |
| Integrated round screen/controller stack | Different mounting and USB/button arrangement; not the two separate modules used by this case |

[View the incompatible examples](INCOMPATIBLE-EXAMPLES.md).


## Estimated cost per radar

**Planning estimates in US dollars, December 7, 2026.** These are budget ranges for marketplace parts and home printing, informed by the shopping examples shared for this build—not guaranteed current seller quotes. Shipping, tax, import charges, tools and printer purchase are excluded. Local-stock suppliers may cost more. Match the confirmed board/display photos above before comparing prices.

| Part | Quantity | Specification | Estimated cost used per radar |
|---|---:|---|---:|
| Controller | 1 | ESP32-C3 SuperMini, USB-C, 4 MB flash, soldered 2.54 mm male headers; 22.5 × 18 mm PCB, 23.8 mm including connector | $2–$5 |
| Display | 1 | Confirmed round blue seven-pin GC9A01 SPI TFT, 1.28 inch, 240 × 240, 3.3 V logic, soldered male headers; 37.8 mm PCB | $3–$7 |
| Jumper leads | 7 | 2.54 mm female-to-female, 10 cm | $0.75–$1.50 |
| USB cable | 1 | USB-A to USB-C **data** cable; also used for power | $2–$5 |
| Power supply | 1 | Regulated USB 5 V, rated 1 A or higher | $4–$8 |
| Screws | 13 | M2 × 6 mm; confirmed socket heads about 3.8 mm diameter, 1.93 mm tall | $1–$2 |
| Display pads | As needed | Thin nonconductive compliant foam; begin around 0.5 mm and adjust to actual stack | $0.25–$0.75 |
| Printed housing and filament | 1 complete set | Home-printed PLA; optional contrasting logo color; includes material for case, base, rear and internal mounts | $2–$5 |
| **Estimated complete radar** | **1** | **Includes USB cable, power supply and home-printed case** | **About $15–$35** |
| **If you already have the cable and power supply** | **1** | **Remaining parts plus home-printed case** | **About $9–$22** |

The housing estimate includes filament once; do not add another filament charge to that total. It is a material allowance rather than a measured slicer quote, and excludes labor, printer wear and electricity. A commercial printing service is additional—request a quote for the complete set.

### What you actually spend at checkout

The table allocates only the parts/material consumed by one radar. Small items often come in packs, so the first purchase can cost more:

- **Jumper leads:** budget about **$3–$6 for 40**. Seven are needed per unit; one 40-lead pack covers five radars with five leads left over.
- **Screws:** allow roughly **$8–$15 for a pack**; check the current price of the confirmed 105-piece listing below. At 13 screws per radar, that pack covers eight complete radars with one screw left over.
- **Filament:** allow about **$15–$25 for a 1 kg PLA spool** if you do not already own filament. Two-color logos can require a second spool; unused filament remains available for other prints.
- **Foam pads:** you may need to buy a small sheet or pack rather than just the amount used.
- Existing suitable cables, USB power supplies and filament can reduce the cash needed. No battery, GPS, ADS-B receiver or flight-data subscription is required for this build.

See the [printing instructions](../3d-printing/instructions/README.md) for housing files and settings.

Tools: 3D printer or printing service, suitable M2 hex driver, computer with USB for loading firmware. Soldering tools are only needed for parts supplied without soldered headers or for direct-wire assembly.

## Display wiring (power unplugged)

| Display | C3 |
|---|---|
| VCC | 3V3 |
| GND | GND |
| RST | GPIO 0 |
| CS | GPIO 1 |
| DC | GPIO 10 |
| SDA / MOSI | GPIO 3 |
| SCL / SCK | GPIO 4 |

BOOT uses GPIO 9 on the board. Some display variants have a separate BL/BLK pin: check the exact module instructions rather than assuming it can be left disconnected. Check actual module dimensions against the fit coupons before printing a full housing. Use the fit coupons in the printing packages before the full housing.

Network: 2.4 GHz Wi-Fi with internet access. No battery, GPS module, or ADS-B receiver is needed for this internet-fed display.

## Confirmed-fit screw listing

Brett confirmed this exact screw listing works with the printed R4.13 setup: [Sutemribor M2 x 6 mm socket-head cap screws, 0.4 mm pitch (Amazon B0CXQ7Q7L3)](https://www.amazon.com/dp/B0CXQ7Q7L3). The linked listing is a 105-piece pack; one complete radar needs **13 screws**. Select **M2 x 6 mm**, not a different variation. Start screws by hand and tighten lightly.

## Confirmed display reference

[See the front/rear photos of the confirmed-fit round GC9A01 and the untested alternatives](SCREENS.md). Only the pictured round blue seven-pin carrier is confirmed for this case; similar-looking screens are not automatic substitutes.

[Full wiring guide (PDF)](../docs/printable/Airline-Radar-Wiring-Guide.pdf) · [Full printed-case assembly guide (PDF)](../docs/printable/Airline-Radar-Case-Assembly-Guide.pdf)
