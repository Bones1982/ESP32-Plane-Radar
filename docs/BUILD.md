# Build and USB upload

For step-by-step Windows and Mac instructions, including first installation and later updates, start with the [README installation guide](../README.md#install-or-update-the-software). The commands below are optional.

Hardware: ESP32-C3 SuperMini with 4 MB flash and GC9A01 display. Install PlatformIO, open this repository root and run:

```sh
pio run -e supermini
pio run -e supermini -t upload
pio device monitor -b 115200
```

PlatformIO handles the correct offsets during upload. For a new board, use a complete upload (bootloader, partitions, boot-app and application), not only the application file. If needed, hold BOOT, tap RESET and release BOOT to enter download mode.

A merged image can be built using `pio run -e supermini -t merge`; it belongs at **0x0**. The app-only `.pio/build/supermini/firmware.bin` belongs at **0x10000** and assumes the matching existing bootloader/partition layout. Do not erase NVS unless you intend to remove Wi-Fi credentials. The device’s own Wi-Fi setup page cannot upload firmware; updates use USB.

After the PlatformIO build installs dependencies, run host checks with `python3 scripts/run_host_tests.py` (C++17 compiler required). The airport/terrain/map datasets are checked into source; normal firmware builds do not download them. Regeneration scripts require additional Python libraries and source datasets as described in scripts/README.md.

The repository includes GitHub Actions workflows for builds and releases. Do not assume a downloadable artifact or release exists: the README method builds the current source locally and uploads it over USB.

## One firmware for all airlines

Build and upload `supermini` for every unit. Select UA, DL, AA, WN, B6 or AS on the Wi-Fi setup screen. The selection is saved; ordinary USB app updates retain it. New units default to UA until a different code is chosen.
