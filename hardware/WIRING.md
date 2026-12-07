# Wiring — ESP32-C3 SuperMini to GC9A01

[Download the full illustrated wiring guide (PDF)](../docs/printable/Airline-Radar-Wiring-Guide.pdf).

Disconnect USB before wiring. Use the printed pin labels, not the physical order in a seller photo. Both modules need soldered 2.54 mm male headers for female-to-female jumper leads.

```mermaid
flowchart LR
  subgraph C3[ESP32-C3 SuperMini]
    V[3V3]
    G[GND]
    R[GPIO 0]
    C[GPIO 1]
    D[GPIO 10]
    M[GPIO 3]
    S[GPIO 4]
  end
  subgraph LCD[GC9A01 display]
    LV[VCC]
    LG[GND]
    LR[RST]
    LC[CS]
    LD[DC]
    LM[SDA / MOSI]
    LS[SCL / SCK]
  end
  V --> LV
  G --> LG
  R --> LR
  C --> LC
  D --> LD
  M --> LM
  S --> LS
```

| Screen pin | C3 pin |
|---|---|
| VCC | 3V3 |
| GND | GND |
| RST | GPIO 0 |
| CS | GPIO 1 |
| DC | GPIO 10 |
| SDA / MOSI | GPIO 3 |
| SCL / SCK | GPIO 4 |

BOOT is the board’s existing GPIO 9 button. USB supplies board power. A separate display BL/BLK pin depends on the exact module: consult its instructions. Never assume VCC or signals are 5 V compatible.

[Parts](PARTS.md) · [Photograph placeholders](../photos/README.md)
