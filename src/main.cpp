// Coordinates startup, button gestures, network collection and display redraws.
/**
 * Plane Radar — WiFi setup, then radar UI on the round GC9A01 display.
 * Based on https://github.com/MatixYo/ESP32-Plane-Radar (MIT, MatixYo).
 * Wi-Fi setup: https://github.com/tzapu/WiFiManager.
 * Custom radar behavior and housing project: Brett Bonner, 2026.
 * Modification record and upstream baseline: docs/CHANGES.md, docs/UPSTREAM.md.
 */

#include <Arduino.h>
#include <WiFi.h>
#include <Preferences.h>

#include "config.h"
#include "project_info.h"
#include "services/tap_gesture.h"
#include "services/startup_legend.h"
#include "hardware/display.h"
#include "services/adsb_client.h"
#include "services/radar_location.h"
#include "services/united_hubs.h"
#include "services/airline_focus.h"
#include "services/airline_picker.h"
#include "services/trail_store.h"
#include "services/airport_pressure.h"
#include "services/wifi_setup.h"
#include "ui/radar_display.h"
#include "ui/radar_range.h"
#include "ui/radar_theme.h"
#include "ui/status_screens.h"

namespace {

bool g_radar_visible = false;
services::AirlinePicker g_airline_picker;
unsigned long g_wifi_down_since = 0;
unsigned long g_last_reconnect_ms = 0;
unsigned long g_last_redraw_ms = 0;
TaskHandle_t g_fetch_task=nullptr;
services::StartupLegend g_startup_legend;
uint32_t g_ignore_taps_until=0;

void showRadarIfConnected() {
  if (WiFi.status() != WL_CONNECTED) {
    g_radar_visible = false;
    return;
  }
  ui::radarDisplayDraw();
  g_radar_visible = true;
}

void onHubTap() {
  const auto previous=services::location::snapshot();
  services::location::selectHub(services::hubs::next(previous.hub_index));
  services::adsb::restoreHub(services::location::snapshot().hub_index);
  if(g_fetch_task)xTaskNotifyGive(g_fetch_task);
  const auto center=services::location::snapshot();
  Serial.printf("Hub: %s (%.6f, %.6f), 50 NM; refreshing live targets; restoring cached trails\n",
                services::location::hubCode(),center.lat,center.lon);
  if(g_radar_visible && WiFi.status()==WL_CONNECTED)ui::radarDisplayDraw();
}

void handleBootButton() {
  static services::TapGesture gesture;
  static bool theme_on_release=false;
  bootButtonPollLongPress();
  // A fresh hold on the key toggles only after release. Continuing to ten seconds
  // still reaches Wi-Fi reset without persisting an accidental theme change.
  if(theme_on_release && !wifiBootButtonPressed()){
    theme_on_release=false;
    ui::radarDisplayToggleDayMode();
    gesture=services::TapGesture{};
    if(WiFi.status()==WL_CONNECTED)ui::radarDisplayDraw();
    return;
  }
  if(bootButtonConsumeKeyHold()){
    g_airline_picker.close();ui::radarDisplayAirlinePickerHide();
    g_startup_legend.dismiss(millis(),true);
    if(ui::radarDisplayLegendVisible())theme_on_release=true;
    else ui::radarDisplayToggleLegend();
    gesture=services::TapGesture{};
    Serial.println(theme_on_release?"Release BOOT to switch day/night":"Color key shown; hold again to switch day/night");
    if(WiFi.status()==WL_CONNECTED)ui::radarDisplayDraw();
    return;
  }
  const bool tap=bootButtonConsumeTap();
  if(g_startup_legend.active()){
    if(g_startup_legend.dismiss(millis(),tap)){
      if(ui::radarDisplayLegendVisible())ui::radarDisplayToggleLegend();
      if(tap)g_ignore_taps_until=millis()+700;
      gesture=services::TapGesture{};
      Serial.println("Startup color key dismissed; live radar shown");
      if(WiFi.status()==WL_CONNECTED)ui::radarDisplayDraw();
    }
    return;
  }
  if(static_cast<int32_t>(millis()-g_ignore_taps_until)<0)return;
  const auto action=gesture.update(millis(),tap);
  if(g_airline_picker.active() || action==services::TapAction::Triple){
    const auto result=g_airline_picker.update(action,services::focus::selected);
    if(result==services::PickerResult::Save){
      Preferences prefs;
      if(prefs.begin("airline_focus",false)){
        const auto written=prefs.putString("code",services::focus::kAirlines[g_airline_picker.candidate()].code);
        prefs.end();
        if(written==2){Serial.println("Airline saved; restarting radar");delay(200);ESP.restart();}
      }
      return;
    }
    if(result==services::PickerResult::Redraw){
      ui::radarDisplayAirlinePickerShow(g_airline_picker.candidate());ui::radarDisplayDraw();
    }else if(result==services::PickerResult::Cancel){
      ui::radarDisplayAirlinePickerHide();ui::radarDisplayDraw();
    }
    return;
  }
  if (action==services::TapAction::Double && WiFi.status()==WL_CONNECTED) {
    if (ui::radarDisplayLegendVisible()) ui::radarDisplayToggleLegend();
    ui::radarDisplayToggleMarkers();
    Serial.printf("Other-airline targets: %s (selected airline always shown)\n",
                  ui::radarDisplayMarkersVisible()?"shown":"hidden");
    ui::radarDisplayDraw();
  } else if (action==services::TapAction::Single) {
    if (ui::radarDisplayLegendVisible()) {
      ui::radarDisplayToggleLegend();
      ui::radarDisplayDraw();
    } else {
      onHubTap();
    }
  }
}

// ADS-B fetch runs on its own task: the HTTPS request blocks for ~1-2 s, and
// keeping it off the main loop lets the radar keep redrawing (dead-reckoned) at
// 4 Hz throughout. The task publishes into the shared aircraft buffer under a
// lock; the render loop reads a snapshot.
void adsbFetchTask(void*) {
  for(;;){
    const auto active_revision=services::location::snapshot().revision;
    if(WiFi.status()==WL_CONNECTED){
      services::pressure::refresh();
      const auto active=services::location::snapshot();
      // Only collect positions and save history for the selected hub.
      // Inactive hubs retain their existing rolling history without new writes.
      services::adsb::fetchHub(active.hub_index,ui::radar::fetchRadiusKm());
      if(services::location::snapshot().revision!=active.revision)continue;
    }
    if(WiFi.status()==WL_CONNECTED && services::location::snapshot().revision!=active_revision)continue;
    // Hub taps wake this wait immediately. The client also enforces the API limit.
    ulTaskNotifyTake(pdTRUE,pdMS_TO_TICKS(3000));
  }
}

}  // namespace

void setup() {
  Serial.begin(115200);
  delay(500);
  Serial.println();
  Serial.printf("Plane Radar %s\n",project::kVersion);
  Serial.printf("Original project: %s @ %s\n",project::kOriginalProject,project::kOriginalCommit);
  Serial.printf("WiFiManager: %s; modifications: %s\n",project::kWifiLibrary,project::kModificationCredit);
  Serial.println("Security: local setup only; browser firmware uploads blocked; normal LAN web portal disabled");

  Preferences focusPrefs;
  if(focusPrefs.begin("airline_focus",false)){
    services::focus::select(focusPrefs.getString("code",services::focus::current().code).c_str());
    if(!focusPrefs.isKey("code"))focusPrefs.putString("code",services::focus::current().code);
    focusPrefs.end();
  }
  bootButtonInit();
  displayInit();
  ui::radarDisplayUnitedSplash();
  Serial.println("Airline startup screen: 3 seconds");
  delay(3000);
  if (wifiShowsSetupScreenOnBoot()) {
    statusScreenPortal();
  }
  services::location::init();
  services::location::selectHub(services::hubs::first()); // Selected airline flagship.
  Serial.printf("Profile center %.6f, %.6f; %s; selected-airline targets and trails / OA trend counts; estimated AGL 1000-30000 ft\n",
                services::location::lat(), services::location::lon(),
                "50 NM");
  Serial.println("Positions: adsb.fi; selected-airline triangles and trails; optional small OA hollow arrows; 50 NM");
  Serial.println("Controls: 1 click hub; 2 clicks OA targets; 3 clicks airline; hold 3s key / 10s Wi-Fi reset");
  Serial.println("Triangles: last 20 readings: 2+ decreases blue, 2+ increases gold, majority wins, ties follow latest; flat/insufficient white; entire trails: descending blue, climbing/departure gold, level/unknown white; age fading retained");
  Serial.println("AGL~ = pressure-corrected altitude minus 2-km terrain; std pressure if METAR unavailable. Terrain: Mapzen/Tilezen, USGS 3DEP/SRTM, NOAA ETOPO1.");
  Serial.println("Shoreline: dim ring, lake boundary; 30-minute recorded trails at 30-second intervals");
  Serial.println("Range: fixed 50 NM");
  Serial.println("Collection: selected hub only; inactive histories retained without background updates");
  Serial.printf("Airline focus: %s; starting airport: %s\n",services::focus::current().code,services::location::hubCode());
  Serial.printf("Current range: %.0f NM; aircraft tags %s; airport labels %d px\n",
                ui::radar::rangeCurrent().outer_km / 1.852f,
                ui::radar::showTagsForRange(ui::radar::rangeCurrent()) ? "on" : "off",
                ui::radar::airportLabelHeightForRange(ui::radar::rangeCurrent()));
  Serial.printf("Display: airport overlay %s; aircraft tags %d px\n",
                ui::radar::showRunways() ? "on" : "off",
                ui::radar::kAircraftTagLabelHeightPx);
  services::adsb::init();
  services::trail_store::begin();

  if (wifiSetupConnect()) {
    services::location::selectHub(services::hubs::first());
    configTime(0, 0, "pool.ntp.org", "time.cloudflare.com");
    if(!ui::radarDisplayLegendVisible())ui::radarDisplayToggleLegend();
    g_startup_legend.start(millis());
    Serial.println("Startup color key: 30 seconds or short click; collecting live data");
    showRadarIfConnected();
  }

  // Start the background ADS-B fetch (pinned to core 0, away from the render
  // loop on core 1). It checks Wi-Fi state each cycle.
  xTaskCreatePinnedToCore(adsbFetchTask, "adsb", 16384, nullptr, 1, &g_fetch_task, 0);
}

void loop() {
  handleBootButton();
  wifiLoop();

  if (WiFi.status() != WL_CONNECTED) {
    if (g_radar_visible) {
      Serial.println("WiFi lost — will reconnect");
      g_radar_visible = false;
    }

    if (g_wifi_down_since == 0) {
      g_wifi_down_since = millis();
    }

    const unsigned long down_ms = millis() - g_wifi_down_since;
    if (down_ms >= config::kWifiDownGraceMs &&
        millis() - g_last_reconnect_ms >= config::kWifiReconnectIntervalMs) {
      g_last_reconnect_ms = millis();
      if (wifiReconnect()) {
        g_wifi_down_since = 0;
        showRadarIfConnected();
      }
    }
  } else {
    g_wifi_down_since = 0;
    if (!g_radar_visible) {
      showRadarIfConnected();
    } else if (millis() - g_last_redraw_ms >= config::kRadarRedrawIntervalMs) {
      // Redraw at 4 Hz with dead-reckoned positions; the ADS-B fetch runs on
      // its own task (adsbFetchTask).
      g_last_redraw_ms = millis();
      ui::radarDisplayRefreshAircraft();
    }
  }

  delay(10);
}
