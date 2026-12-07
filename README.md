# Airline Hub Radar — ESP32 Flight Tracker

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
- [Install or update — Windows and Mac](#install-or-update-the-software)
- [Build and USB upload (advanced)](docs/BUILD.md)

## Install or update the software

These steps load the **current public version from this repository** onto the ESP32-C3 SuperMini. Use the same steps for a new build or an existing radar. One firmware supports all six airlines; choose the airline on the display/setup screen.

You need an internet connection, a **USB data cable**, and the [confirmed ESP32-C3 SuperMini](hardware/PARTS.md). Connect only the radar you want to update. An assembled unit can stay in its case for a normal upload. Updates replace the installed application, including a personal Christmas version if one is installed.

### Windows — first installation

1. Install [Visual Studio Code](https://code.visualstudio.com/download) for Windows.
2. Open Visual Studio Code. Click **Extensions** on the left (or press **Ctrl+Shift+X**), search for **PlatformIO IDE**, and install the extension published by **PlatformIO**. Wait for its installation to finish; restart Visual Studio Code if prompted. You do not need to install Arduino IDE or PlatformIO separately.
3. [Download the current project ZIP](https://github.com/Bones1982/ESP32-Plane-Radar/archive/refs/heads/main.zip). In File Explorer, right-click the ZIP and choose **Extract All**. Open the extracted folder to find `ESP32-Plane-Radar-main`.
4. In Visual Studio Code, choose **File → Open Folder** and select the folder containing **`platformio.ini`**. If asked whether you trust this downloaded project, confirm after checking it came from this repository. Do not create a new PlatformIO project.
5. Plug the C3 into the computer with the USB data cable. Disconnect other ESP boards and close any serial monitor or browser flasher that may be using it.
6. Click the **PlatformIO** icon on the left. Under **PROJECT TASKS**, expand **supermini → General** and click **Build**. Wait for **SUCCESS**. The first build downloads tools and libraries and can take several minutes.
7. In the same list, click **Upload**. Wait for **SUCCESS** before unplugging anything. PlatformIO installs the required boot files and application automatically, including on a brand-new board.
8. Unplug and reconnect USB if the radar does not restart by itself. Continue with **After installation** below.

### Mac — first installation

1. Install [Visual Studio Code](https://code.visualstudio.com/download) for macOS. Move it into **Applications** and open it.
2. Click **Extensions** on the left (or press **Command+Shift+X**), search for **PlatformIO IDE**, and install the extension published by **PlatformIO**. Wait for its installation to finish; restart Visual Studio Code if prompted. You do not need Arduino IDE or a separate PlatformIO installation.
3. [Download the current project ZIP](https://github.com/Bones1982/ESP32-Plane-Radar/archive/refs/heads/main.zip). In Finder, double-click the ZIP if it has not already expanded. Locate `ESP32-Plane-Radar-main`.
4. In Visual Studio Code, choose **File → Open Folder** and select the folder containing **`platformio.ini`**. If asked whether you trust this downloaded project, confirm after checking it came from this repository. Do not create a new PlatformIO project.
5. Connect the C3 using a USB data cable and, if needed, a USB adapter that supports data. Allow the accessory if macOS asks. Disconnect other ESP boards and close any serial monitor or browser flasher.
6. Click the **PlatformIO** icon on the left. Under **PROJECT TASKS**, expand **supermini → General** and click **Build**. Wait for **SUCCESS**. Allow several minutes for the first download and build.
7. Click **Upload** in the same list. Wait for **SUCCESS** before unplugging anything. PlatformIO handles the boot files and application for a new board automatically.
8. Unplug and reconnect USB if the radar does not restart by itself. Continue below.

### Updating later — Windows or Mac

1. Leave Visual Studio Code and PlatformIO installed; you only need to install them once.
2. Download the [current project ZIP](https://github.com/Bones1982/ESP32-Plane-Radar/archive/refs/heads/main.zip) again. Extract it into a **new folder**, so you do not accidentally upload an older copy or mix old and new files. Windows: **Extract All**. Mac: double-click the ZIP in Finder.
3. In Visual Studio Code, use **File → Open Folder** to open the new folder containing `platformio.ini`.
4. Connect only the radar being updated. Choose **PlatformIO → PROJECT TASKS → supermini → General → Build**, wait for **SUCCESS**, then choose **Upload** and wait for **SUCCESS** again.
5. Restart the radar if needed. Normal uploads retain saved Wi-Fi and public airline settings. **Do not run Erase Flash** for an ordinary update. The trails start collecting again after restart.

### After installation

1. On a new board, connect your phone or computer to **PlaneRadar-Setup**. If the setup page does not open automatically, visit **http://192.168.4.1** while connected to that network.
2. Choose your **2.4 GHz Wi-Fi**, enter its password, and set the airline code: **UA, DL, AA, WN, B6 or AS**. Save and allow the radar to restart/connect. Reconnect your phone/computer to its normal Wi-Fi afterward.
3. On an updated unit with saved settings, setup is normally skipped. The airline logo and instructions appear before the radar; the instructions stay for up to **30 seconds**, or until a button click. Allow time for targets and trails to build.
4. To change airline later, **triple-click** the button; single-click to browse, double-click to save/restart, or triple-click to cancel. For a different Wi-Fi network, hold the button for **10 seconds** to clear Wi-Fi and reopen setup.

### If the upload will not start

- **No board/port found:** try a known USB **data** cable and a direct computer USB port. Windows ports usually look like `COM3`; Mac ports usually look like `/dev/cu.usbmodem…`. If several boards are attached, unplug all but the one you want to load.
- **Cannot connect:** hold **BOOT**, press and release **RESET** (sometimes marked **RST**), then release **BOOT**. Try **Upload** again. After a successful upload, press RESET or unplug/reconnect to run the radar. If the buttons are inaccessible, try an ordinary unplug/replug first; power off before opening the case to reach them.
- **Port busy:** close serial monitors and browser flashers, then retry.
- **Build fails:** check the internet connection and let PlatformIO finish installing its tools. Confirm you opened the folder with `platformio.ini`, and that the task is **supermini**.
- **Upload succeeds but the screen stays blank:** unplug power and check the [wiring guide](hardware/WIRING.md). A verified upload does not confirm the display wiring.

For optional command-line instructions and firmware file addresses, see [Build and USB upload](docs/BUILD.md). The installation buttons above follow the [official PlatformIO instructions](https://docs.platformio.org/en/latest/integration/ide/vscode.html).

## What is included

- Six selectable airline focuses: **UA, DL, AA, WN, B6, AS**. Mainline ICAO callsigns identify the airline; regional codeshares are not inferred.
- Airline-specific airport cycles, starting at the flagship/corporate airport and proceeding eastward with a western wrap.
- Offline water/shoreline maps and approximate 2-km terrain grids for all 34 unique airport centers.
- Estimated AGL filters, blue/gold target trends, whole-trail coloring and age fading. Unknown targets/trails are white at night and dark gray by day.
- Saved day/night colors: hold three seconds to open the key, release, then hold three seconds again and release to switch modes.
- Non-overlapping selected-airline flight-number labels when there are at most ten displayed targets; labels may be omitted when no safe placement exists.
- Wi-Fi setup plus saved airline selection. No Christmas screen.
- Selected-airline logo at startup; triple-click airline selection, three-second hold for the key, and yellow/red stale-data indications.

Only the selected airport is polled. Other airports do not collect data in the background. The public firmware has been built and USB-uploaded to the confirmed C3 hardware. The steps above build the current source directly; no prebuilt release download is required.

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
