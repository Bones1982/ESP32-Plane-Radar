# User guide

## First setup

1. Power the assembled display using USB.
2. Join its **PlaneRadar-Setup** Wi-Fi network with a phone/computer.
3. Open **http://192.168.4.1**. Choose your 2.4 GHz home network and enter its password.
4. Set airline focus to **UA**, **DL**, **AA**, **WN**, **B6** or **AS**. United is the default. Codes are case-insensitive; invalid codes retain the current selection.
5. Save and wait for the radar. It starts at the airline’s first airport. Airline selection is saved across restarts, and its logo appears at startup.

The setup access point uses local HTTP. After connection its web server closes; the device’s home-network address does not provide a settings page. To change airline later, triple-click to open the selector, single-click to browse and double-click to save/restart; triple-click cancels. To change Wi-Fi, hold BOOT for ten seconds and repeat setup. This erases saved Wi-Fi; the airline code is prefilled with the previous choice.

## Software update link

The setup home page and Wi-Fi form include **Update Software**. It opens this repository’s Windows/Mac USB installation guide; it does not install firmware on the radar. Your phone/computer needs internet access to open GitHub. If the setup network has no internet, finish setup and reconnect to your normal Wi-Fi before opening the guide.

## Button controls

| Action | Result |
|---|---|
| One short click | Next airport in the selected airline’s cycle |
| Double-click | Toggle other-airliner (OA) markers |
| Triple-click | Open airline selection (single: next, double: save/restart, triple: cancel) |
| Hold three seconds | Open the color key; when already on the key, release after a new three-second hold to toggle day/night |
| Hold ten seconds | Clear Wi-Fi and reopen setup |

The three-second key can appear during a longer hold; continue holding to reach the ten-second reset. At startup the key stays for 30 seconds or until a short click; data collection runs while it is displayed.

## Day and night colors

Night is the default. To change it, open the color key with a three-second hold, release the button, then hold it again for three seconds and release. If the startup key is already visible, just use one three-second hold and release. The key shows **DAY** or **NIGHT** and the toggle instruction. Short-click to return to the radar.

The selected mode is saved across restarts. Day mode uses a light background, clearly filled blue lakes/ocean, darker shorelines and softer river strokes. It uses darker blue/gold and dark gray for unknown aircraft/trails; night mode uses the existing dark background and white unknown markers. Trail age fades toward the background in day mode. These are palette changes only: filters, classifications and trail duration stay the same. Splash artwork is unchanged.

A continuous hold still reaches Wi-Fi reset at ten seconds. Release after the three-second hold to switch colors without resetting Wi-Fi.

## Read the display

The selected airline has filled directional triangles and trails. OA uses smaller hollow directional arrows when enabled, with no OA trails. The first counter row uses the chosen airline code; OA counts other aircraft matching an airliner equipment allowlist. The counters show totals and descending/climbing/unknown categories.

Targets use the last 20 altitude readings: at least two changes are needed; the direction with more changes wins, and ties use the most recent change. Blue means descending, gold means climbing, white means insufficient direction data. These are estimates, not confirmed routes.

Trail color uses latest altitude first: below 2,000 ft estimated AGL is blue; otherwise above 10,000 ft corrected MSL is gold; otherwise the recent trend decides, with white when insufficient. The whole retained line uses that classification and fades with age. Trails retain up to 30 minutes of observed data and do not fill gaps retroactively.

The filter is 1,000–30,000 ft estimated AGL; ground reports are excluded. AGL is pressure-corrected altitude minus approximate 2-km terrain, using standard pressure if recent METAR pressure is unavailable. It is less accurate over steep terrain or with stale/missing pressure data.

The view is always **50 NM**. Flight-number labels appear only with at most ten visible targets, and may be omitted to prevent collisions. Edge markers preserve target colors.

The bottom timer shows data age. At 30 seconds a yellow ring/background appears; above 60 seconds it turns red. Retained colors do not all reset merely because an update is late. Targets expire after 120 seconds without a fresh report.

[Airport cycles](AIRPORTS.md) · [Troubleshooting](FAQ.md)
