// Records firmware identity, original-source provenance and modification credits.
#pragma once
// Original radar application: MatixYo/ESP32-Plane-Radar (MIT).
// Wi-Fi setup dependency: tzapu/WiFiManager (separate upstream library).
// See docs/UPSTREAM.md and docs/CHANGES.md for provenance and Brett Bonner's changes.
namespace project {
constexpr char kVersion[]="v1.1.5-public02-airline-picker";
constexpr char kOriginalProject[]="https://github.com/MatixYo/ESP32-Plane-Radar";
constexpr char kOriginalCommit[]="139a3ac7d173d0f1a03ac66d121e2dc8aba35718";
constexpr char kWifiLibrary[]="https://github.com/tzapu/WiFiManager";
constexpr char kModificationCredit[]="Brett Bonner, 2026";
}
