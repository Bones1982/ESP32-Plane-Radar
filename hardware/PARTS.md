# Parts for one radar (R4.13 housing)

| Part | Quantity | Specification |
|---|---:|---|
| Controller | 1 | ESP32-C3 SuperMini, USB-C, 4 MB flash, soldered 2.54 mm male headers; housing designed for 22.5 × 18 mm PCB, 23.8 mm including connector |
| Display | 1 | 1.28 inch round GC9A01 SPI TFT, 240 × 240, 3.3 V logic, soldered male headers; housing designed for 37.8 mm PCB |
| Jumper leads | 7 | 2.54 mm female-to-female, 10 cm; seven-pin display without separate backlight pin |
| USB cable | 1 | USB-A to USB-C data cable (must carry data for flashing) |
| Power supply | 1 | Regulated USB 5 V, rated 1 A or higher |
| Screws | 13 | M2 × 6 mm; tested design uses socket heads about 3.8 mm diameter, 1.93 mm tall |
| Display pads | As needed | Thin nonconductive compliant foam; begin around 0.5 mm and adjust to actual PCB stack |
| Printed housing | 1 set | See the housing release you use; model files are not yet published here |
| Filament | As needed | PLA; optional contrasting logo color; see ../3d-printing/instructions/README.md |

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

BOOT uses GPIO 9 on the board. Some display variants have a separate BL/BLK pin: check the exact module instructions rather than assuming it can be left disconnected. Check actual module dimensions against the fit coupons before printing a full housing. The local housing remains a fit prototype; public model files are pending.

Network: 2.4 GHz Wi-Fi with internet access. No battery, GPS module, or ADS-B receiver is needed for this internet-fed display.
