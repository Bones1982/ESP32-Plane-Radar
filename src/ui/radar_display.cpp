#include "ui/radar_display.h"

#include <Arduino.h>
#include <lgfx/v1/lgfx_fonts.hpp>

#include <algorithm>
#include <cmath>
#include <cstdlib>

#include "config.h"
#include "hardware/display.h"
#include "hardware/display_font.h"
#include "services/adsb_client.h"
#include "services/radar_location.h"
#include "ui/radar_range.h"
#include "ui/target_style.h"
#include "ui/label_layout.h"
#include "ui/feed_status.h"
#include "ui/radar_theme.h"
#include "ui/runway_overlay.h"
#include "ui/trail_history.h"
#include "ui/trail_segment.h"
#include "ui/altitude_color.h"
#include "data/hub_water.h"
#include "data/united_splash_logo.h"
#include "data/airline_splashes.h"
#include "services/trail_store.h"
#include "services/hub_weather.h"

namespace ui {
namespace radar {

uint16_t kColorBackground = 0x0000;
uint16_t kColorGrid = 0x0320;
uint16_t kColorLabel = 0xFFFF;
uint16_t kColorCenter = 0xFFFF;
uint16_t kColorAircraft = 0x001F;
uint16_t kColorTrackVector = 0xFFFF;
uint16_t kColorTagType = 0x5DFF;
uint16_t kColorTagAltitude = 0xFFE0;
uint16_t kColorRunway = 0x4D5F;
uint16_t kColorRunwayLabel = 0x7DFF;

}  // namespace radar

namespace {

bool s_legend_visible = false;
bool s_airline_picker_visible=false;
unsigned s_airline_candidate=0;
bool s_other_visible = false;
ui::trails::History s_history;
unsigned long s_history_update_ms = 0;
uint32_t s_feed_snapshot_ms=0,s_feed_wait_since=0;
bool s_drawn_trails[trails::kTrackCount]={};
bool s_label_metrics_ready = false;
bool s_cardinal_use_vlw = false;
bool s_scale_use_vlw = false;
float s_cardinal_vlw_size = 0.56f;
float s_scale_vlw_size = 0.50f;
float s_tag_vlw_size = 0.56f;
const lgfx::GFXfont* s_cardinal_gfx = &fonts::FreeSansBold12pt7b;
const lgfx::GFXfont* s_scale_gfx = &fonts::FreeSansBold9pt7b;
const lgfx::GFXfont* s_tag_gfx = &fonts::FreeSansBold12pt7b;

bool s_tag_label_metrics_ready = false;
bool s_tag_use_vlw = false;

int s_scale_label_max_w = 0;
int s_scale_label_h = 0;

lgfx::LovyanGFX* s_draw = &tft;
LGFX_Sprite s_frame(&tft);
bool s_frame_ready = false;

class DrawScope {
 public:
  explicit DrawScope(lgfx::LovyanGFX& gfx) : prev_(s_draw) { s_draw = &gfx; }
  ~DrawScope() { s_draw = prev_; }

 private:
  lgfx::LovyanGFX* prev_;
};

int absDiff(int a, int b) { return std::abs(a - b); }

int measureGfxHeight(const lgfx::GFXfont& font) {
  tft.setFont(&font);
  tft.setTextSize(1);
  return tft.fontHeight();
}

int measureVlwHeight(float size) {
  tft.setTextSize(size);
  return tft.fontHeight();
}

float findVlwSizeForHeight(int target_px) {
  float lo = 0.25f;
  float hi = 1.2f;
  for (int i = 0; i < 16; ++i) {
    const float mid = (lo + hi) * 0.5f;
    if (measureVlwHeight(mid) < target_px) {
      lo = mid;
    } else {
      hi = mid;
    }
  }
  return hi;
}

void applyScaleStyle();

const lgfx::GFXfont* pickGfxFontClosest(
    int target_px, const lgfx::GFXfont* const* candidates, size_t count) {
  const lgfx::GFXfont* best = candidates[0];
  int best_diff = absDiff(measureGfxHeight(*best), target_px);

  for (size_t i = 1; i < count; ++i) {
    const int diff = absDiff(measureGfxHeight(*candidates[i]), target_px);
    if (diff < best_diff) {
      best_diff = diff;
      best = candidates[i];
    }
  }
  return best;
}

void initLabelMetrics() {
  if (s_label_metrics_ready) {
    return;
  }

  const int cardinal_target = radar::kCardinalLabelHeightPx;

  if (displayFontIsSmooth()) {
    s_cardinal_use_vlw = true;
    s_cardinal_vlw_size = findVlwSizeForHeight(cardinal_target);
    const int cardinal_h = measureVlwHeight(s_cardinal_vlw_size);
    const int scale_target = cardinal_h - radar::kScaleBelowCardinalPx;
    s_scale_use_vlw = true;
    s_scale_vlw_size = findVlwSizeForHeight(scale_target);
  } else {
    const lgfx::GFXfont* cardinal_candidates[] = {&fonts::FreeSansBold12pt7b,
                                                  &fonts::FreeSansBold9pt7b};
    s_cardinal_gfx =
        pickGfxFontClosest(cardinal_target, cardinal_candidates, 2);
    s_cardinal_use_vlw = false;

    const int cardinal_h = measureGfxHeight(*s_cardinal_gfx);
    const int scale_target = cardinal_h - radar::kScaleBelowCardinalPx;
    const lgfx::GFXfont* scale_candidates[] = {&fonts::FreeSansBold9pt7b,
                                               &fonts::FreeSansBold12pt7b};
    s_scale_gfx = pickGfxFontClosest(scale_target, scale_candidates, 2);
    s_scale_use_vlw = false;
  }

  applyScaleStyle();
  s_scale_label_h = tft.fontHeight();
  s_scale_label_max_w = 0;
  char label[12];
  for (size_t i = 0; i < radar::kRangePresetCount; ++i) {
    for (bool miles : {false, true}) {
      radar::formatRing3Label(label, sizeof(label), radar::labelDistanceKm(radar::kRangePresets[i]),
                              miles);
      const int w = tft.textWidth(label);
      if (w > s_scale_label_max_w) {
        s_scale_label_max_w = w;
      }
    }
  }

  s_label_metrics_ready = true;
}

void initTagLabelMetrics() {
  if (s_tag_label_metrics_ready) {
    return;
  }

  const int target = radar::kAircraftTagLabelHeightPx;
  if (displayFontIsSmooth()) {
    s_tag_use_vlw = true;
    s_tag_vlw_size = findVlwSizeForHeight(target);
  } else {
    const lgfx::GFXfont* tag_candidates[] = {&fonts::FreeSansBold12pt7b,
                                               &fonts::FreeSansBold9pt7b};
    s_tag_gfx = pickGfxFontClosest(target, tag_candidates, 2);
    s_tag_use_vlw = false;
  }

  s_tag_label_metrics_ready = true;
}

uint16_t logicalColor(uint8_t r, uint8_t g, uint8_t b) {
  return config::kDisplayRgbOrder ? tft.color565(b,g,r) : tft.color565(r,g,b);
}

void initPalette() {
  radar::kColorBackground = logicalColor(8,12,16);
  radar::kColorGrid = logicalColor(40,48,56);
  radar::kColorLabel = logicalColor(184,196,208);
  radar::kColorCenter = logicalColor(200,208,216);
  radar::kColorAircraft = logicalColor(255,0,0);
  radar::kColorTrackVector = logicalColor(64,96,120);
  radar::kColorTagType = logicalColor(160,188,208);
  radar::kColorTagAltitude = logicalColor(184,200,216);
  radar::kColorRunway = logicalColor(96,120,136);
  radar::kColorRunwayLabel = logicalColor(184,196,208);
}

constexpr float kKmPerDeg = 111.0f;
constexpr float kDegToRad = 3.14159265f / 180.0f;

void offsetKmFromCenter(float lat, float lon, float* dx_km, float* dy_km,
                        float* dist_km) {
  // Longitude degrees shrink toward the poles; scale by cos(latitude) so
  // east-west distance isn't overstated away from the equator.
  const float center_lat_rad =
      static_cast<float>(services::location::lat()) * kDegToRad;
  *dx_km = static_cast<float>(lon - services::location::lon()) * kKmPerDeg *
           cosf(center_lat_rad);
  *dy_km =
      static_cast<float>(lat - services::location::lat()) * kKmPerDeg;
  *dist_km = sqrtf((*dx_km) * (*dx_km) + (*dy_km) * (*dy_km));
}

/**
 * Dead-reckon an aircraft's position from its last-fetched fix along its ground
 * track, so it moves smoothly between ADS-B updates. Uses the same flat
 * 1° ≈ 111 km projection as offsetKmFromCenter(), so it round-trips exactly.
 */
void extrapolatedLatLon(const services::adsb::Aircraft& plane,
                        unsigned long base_ms, float* lat, float* lon) {
  *lat = plane.lat;
  *lon = plane.lon;
  if (base_ms == 0 || plane.gs_knots <= 0.0f) {
    return;
  }
  // Elapsed since the fix was measured = time since fetch + the fix's own age.
  const unsigned long elapsed_ms = std::min<unsigned long>(15000,(millis() - base_ms) + plane.pos_age_ms);
  const float elapsed_h = static_cast<float>(elapsed_ms) / 3600000.0f;
  const float dist_km = plane.gs_knots * 1.852f * elapsed_h;  // knots -> km
  if (dist_km <= 0.0f) {
    return;
  }
  constexpr float kDegToRad = 0.01745329252f;
  const float rad = plane.track_deg * kDegToRad;  // track: 0 = N, 90 = E
  *lat = plane.lat + (dist_km * cosf(rad)) / kKmPerDeg;
  *lon = plane.lon + (dist_km * sinf(rad)) /
      (kKmPerDeg * cosf(plane.lat * kDegToRad));
}

float innerRingMaxKm() {
  const float outer_km = radar::rangeCurrent().outer_km;
  return outer_km * (static_cast<float>(radar::kGridOuterRadius -
                                       radar::kAircraftInsideRingInsetPx) /
                     static_cast<float>(radar::kGridOuterRadius));
}

/** Flat lat/lon as x/y: 1° ≈ 111 km, north = screen up. */
void latLonToScreen(float lat, float lon, int* out_x, int* out_y) {
  const float outer_km = radar::rangeCurrent().outer_km;
  const float px_per_km = static_cast<float>(radar::kGridOuterRadius) / outer_km;

  float dx_km = 0.0f;
  float dy_km = 0.0f;
  float dist_km = 0.0f;
  offsetKmFromCenter(lat, lon, &dx_km, &dy_km, &dist_km);

  *out_x = radar::kCenterX + static_cast<int>(lroundf(dx_km * px_per_km));
  *out_y = radar::kCenterY - static_cast<int>(lroundf(dy_km * px_per_km));
}

bool isInsideOuterRingKm(float dist_km) { return dist_km <= innerRingMaxKm(); }

int distSqFromCenter(int x, int y) {
  const int dx = x - radar::kCenterX;
  const int dy = y - radar::kCenterY;
  return dx * dx + dy * dy;
}

bool isInsideOuterRing(int x, int y) {
  const int max_r = radar::kGridOuterRadius - radar::kAircraftInsideRingInsetPx;
  return distSqFromCenter(x, y) <= max_r * max_r;
}

/** Rim dot from true bearing; always on screen edge (even if target is 50+ km away). */
bool beyondRingEdgeDotFromLatLon(float lat, float lon, int* out_x, int* out_y) {
  float dx_km = 0.0f;
  float dy_km = 0.0f;
  float dist_km = 0.0f;
  offsetKmFromCenter(lat, lon, &dx_km, &dy_km, &dist_km);
  if (dist_km < 0.01f) {
    return false;
  }
  if (isInsideOuterRingKm(dist_km)) {
    return false;
  }

  const int cx = radar::kCenterX;
  const int cy = radar::kCenterY;
  const int rim_r = radar::kCenterX - radar::kBeyondRingScreenMarginPx;
  const float angle_rad = atan2f(dx_km, dy_km);

  *out_x = cx + static_cast<int>(lroundf(sinf(angle_rad) * rim_r));
  *out_y = cy - static_cast<int>(lroundf(cosf(angle_rad) * rim_r));
  return true;
}

bool compactTargets() {
  return radar::rangeCurrent().outer_km >= 100.0f * 1.609344f;
}

float targetSymbolScale() { return compactTargets() ? 0.65f : 1.0f; }

uint16_t trendColor(services::adsb::AltitudeTrend trend) {
  if(trend==services::adsb::AltitudeTrend::Descending) return logicalColor(0,128,255);
  if(trend==services::adsb::AltitudeTrend::Climbing) return logicalColor(255,192,0);
  return logicalColor(216,224,232);
}

uint16_t trailTrendColor(services::adsb::AltitudeTrend trend) {
  return trendColor(trend);
}

void drawBeyondRingDot(int x, int y, services::adsb::AltitudeTrend trend) {
  s_draw->fillSmoothCircle(x, y, compactTargets() ? 2 : radar::kBeyondRingDotRadiusPx,
                           trendColor(trend));
}

void clipPointToOuterRing(int x0, int y0, int* x1, int* y1) {
  const int max_r = radar::kGridOuterRadius;
  const int max_r_sq = max_r * max_r;
  if (distSqFromCenter(*x1, *y1) <= max_r_sq) {
    return;
  }

  const int dx = *x1 - x0;
  const int dy = *y1 - y0;
  float t = 1.0f;
  for (int step = 0; step < 20; ++step) {
    const int px = x0 + static_cast<int>(lroundf(dx * t));
    const int py = y0 + static_cast<int>(lroundf(dy * t));
    if (distSqFromCenter(px, py) <= max_r_sq) {
      *x1 = px;
      *y1 = py;
      return;
    }
    t -= 0.05f;
    if (t <= 0.0f) {
      *x1 = x0;
      *y1 = y0;
      return;
    }
  }
}

void noseTip(int cx, int cy, float heading_deg, int* tip_x, int* tip_y) {
  constexpr float kDegToRad = 0.01745329252f;
  const float rad = heading_deg * kDegToRad;
  *tip_x = cx + static_cast<int>(lroundf(sinf(rad) * radar::kAircraftNoseLenPx * targetSymbolScale()));
  *tip_y = cy - static_cast<int>(lroundf(cosf(rad) * radar::kAircraftNoseLenPx * targetSymbolScale()));
}

void drawHeadingTriangle(int cx, int cy, float heading_deg, uint16_t color) {
  constexpr float kDegToRad = 0.01745329252f;
  const float rad = heading_deg * kDegToRad;
  const float sin_h = sinf(rad);
  const float cos_h = cosf(rad);

  int tip_x = 0;
  int tip_y = 0;
  noseTip(cx, cy, heading_deg, &tip_x, &tip_y);

  const int base_x =
      cx - static_cast<int>(lroundf(sin_h * static_cast<float>(radar::kAircraftTailLenPx) * targetSymbolScale()));
  const int base_y =
      cy + static_cast<int>(lroundf(cos_h * static_cast<float>(radar::kAircraftTailLenPx) * targetSymbolScale()));

  const int wing_x = static_cast<int>(lroundf(cos_h * radar::kAircraftTailHalfPx * targetSymbolScale()));
  const int wing_y = static_cast<int>(lroundf(sin_h * radar::kAircraftTailHalfPx * targetSymbolScale()));

  s_draw->fillTriangle(tip_x, tip_y, base_x + wing_x, base_y + wing_y,
                       base_x - wing_x, base_y - wing_y, color);
}

void drawOtherHeadingMarker(int x,int y,float heading,uint16_t color){
  const float a=heading*.01745329252f,dx=std::sin(a),dy=-std::cos(a);
  const int nx=x+std::lround(dx*4),ny=y+std::lround(dy*4);
  const int bx=x-std::lround(dx*2),by=y-std::lround(dy*2);
  s_draw->drawTriangle(nx,ny,bx+std::lround(-dy*3),by+std::lround(dx*3),
                           bx-std::lround(-dy*3),by-std::lround(dx*3),color);
  s_draw->drawLine(bx,by,x-std::lround(dx*5),y-std::lround(dy*5),color);
}

uint16_t fadedColor(uint16_t color, float strength) {
  const uint16_t r = static_cast<uint16_t>(((color >> 11) & 31) * strength);
  const uint16_t g = static_cast<uint16_t>(((color >> 5) & 63) * strength);
  const uint16_t b = static_cast<uint16_t>((color & 31) * strength);
  return (r << 11) | (g << 5) | b;
}

bool drawTrailSegment(int ax,int ay,int bx,int by,uint16_t color){
  if(!trails::clipSegment(ax,ay,bx,by))return false;
  s_draw->drawLine(ax,ay,bx,by,color);return true;
}

void drawHistoryTrails(const services::adsb::Aircraft* planes,size_t count,unsigned long base_ms){
  std::memset(s_drawn_trails,0,sizeof(s_drawn_trails));
  const uint32_t now=millis();const auto* tracks=s_history.tracks();
  for(unsigned t=0;t<trails::kTrackCount;++t){
    const auto& track=tracks[t];if(!track.count || now-track.last_seen>trails::kLifetimeMs)continue;
    auto trend=static_cast<services::adsb::AltitudeTrend>((track.direction>>1)&3);
    if(base_ms && now-base_ms<=30000){
      for(size_t i=0;i<count;++i)if(std::strcmp(planes[i].hex,track.hex)==0){trend=planes[i].arrival_blue ? services::adsb::AltitudeTrend::Descending : planes[i].departure_green ? services::adsb::AltitudeTrend::Climbing : planes[i].trend;break;}
    }
    s_history.setTrailTrend(track.hex,static_cast<uint8_t>(trend));
    const uint16_t color=trailTrendColor(trend);
    bool have_previous=false;int px=0,py=0;
    for(uint16_t index=track.head;index!=trails::kNoPoint;index=s_history.node(index).next){
      const auto& fix=s_history.node(index).point;const uint32_t age=trails::ageMs(fix,now);
      if(age>trails::kLifetimeMs){have_previous=false;continue;}
      if(trails::startsSegment(fix))have_previous=false;
      int tx,ty;latLonToScreen(s_history.latitude(fix),s_history.longitude(fix),&tx,&ty);
      if(have_previous){
        const float strength=.35f+.35f*(1.0f-static_cast<float>(age)/trails::kLifetimeMs);
        if(drawTrailSegment(px,py,tx,ty,fadedColor(color,strength)))s_drawn_trails[t]=true;
      }
      px=tx;py=ty;have_previous=true;
    }
  }
}

void drawHistoryConnection(const services::adsb::Aircraft& plane,int x,int y,unsigned long base_ms){
  const auto* track=s_history.find(plane.hex);if(!track || !track->count)return;
  const auto& fix=s_history.node(track->tail).point;
  if(trails::ageMs(fix,millis())>120000)return;
  int px,py;latLonToScreen(s_history.latitude(fix),s_history.longitude(fix),&px,&py);
  if(drawTrailSegment(px,py,x,y,fadedColor(trailTrendColor(base_ms && millis()-base_ms<=30000 ? (plane.arrival_blue ? services::adsb::AltitudeTrend::Descending : plane.departure_green ? services::adsb::AltitudeTrend::Climbing : plane.trend) : static_cast<services::adsb::AltitudeTrend>((track->direction>>1)&3)),.7f)))
    s_drawn_trails[track-s_history.tracks()]=true;
}

void drawCounts(services::adsb::OtherAirlineCounts united,services::adsb::OtherAirlineCounts airlines,unsigned long base_ms,bool cached){
  s_draw->setFont(&fonts::Font0);s_draw->setTextSize(1);
  s_draw->setTextDatum(textdatum_t::top_center);
  char label[24];
  const services::adsb::OtherAirlineCounts rows[]={united,airlines};
  const char* names[]={services::focus::current().code,"OA"};
  const uint16_t colors[]={logicalColor(0,150,255),logicalColor(255,195,0),logicalColor(255,255,255)};
  for(unsigned row=0;row<2;++row){
    const int y=37+row*12;
    s_draw->setTextColor(radar::kColorLabel,radar::kColorBackground);
    s_draw->drawString(names[row],44,y);
    snprintf(label,sizeof(label),"T:%u",rows[row].total());s_draw->drawString(label,78,y);
    const unsigned values[]={rows[row].descending,rows[row].climbing,rows[row].unknown};
    for(unsigned i=0;i<3;++i){
      s_draw->setTextColor(colors[i],radar::kColorBackground);
      snprintf(label,sizeof(label),"%u",values[i]);s_draw->drawString(label,112+i*36,y);
    }
  }
  s_draw->setTextColor(radar::kColorLabel,radar::kColorBackground);
  if(base_ms)snprintf(label,sizeof(label),"%s %lus",cached?"cached":"updated",(millis()-base_ms)/1000);
  else snprintf(label,sizeof(label),"updating targets");
  const auto status=feedStatus(millis()-(base_ms?base_ms:s_feed_wait_since));
  const uint16_t badge=status==FeedStatus::Stale?logicalColor(170,0,0):
                       status==FeedStatus::Delayed?logicalColor(155,110,0):radar::kColorBackground;
  const int badge_width=s_draw->textWidth(label)+8;
  s_draw->fillRect(120-badge_width/2,208,badge_width,11,badge);
  s_draw->setTextColor(logicalColor(255,255,255),badge);
  s_draw->drawString(label,120,210);
}

void applyTagStyle() {
  if (s_tag_use_vlw) {
    displayFontSetSmoothSize(*s_draw, s_tag_vlw_size);
  } else {
    displayFontSetBitmap(*s_draw, s_tag_gfx);
  }
}

int measureTagBlockWidth(const services::adsb::Aircraft& plane) {
  applyTagStyle();
  int max_w = 0;
  if (plane.callsign[0] != '\0') {
    const int w = s_draw->textWidth(plane.callsign);
    if (w > max_w) {
      max_w = w;
    }
  }
  if (plane.type[0] != '\0') {
    const int w = s_draw->textWidth(plane.type);
    if (w > max_w) {
      max_w = w;
    }
  }
  if (plane.alt[0] != '\0') {
    const int w = s_draw->textWidth(plane.alt);
    if (w > max_w) {
      max_w = w;
    }
  }
  return max_w;
}


struct AircraftDrawItem {
  size_t index = 0;
  int x = 0;
  int y = 0;
  int dist_sq = 0;
};

struct BeyondDotDrawItem {
  uint8_t index=0;
  bool other=false;
  float heading=0;
  services::adsb::AltitudeTrend trend = services::adsb::AltitudeTrend::Unknown;
  int x = 0;
  int y = 0;
  int dist_sq = 0;
};

void sortDrawItemsFarFirst(AircraftDrawItem* items, size_t count) {
  for (size_t i = 1; i < count; ++i) {
    const AircraftDrawItem key = items[i];
    size_t j = i;
    while (j > 0 && items[j - 1].dist_sq < key.dist_sq) {
      items[j] = items[j - 1];
      --j;
    }
    items[j] = key;
  }
}

void sortBeyondDotsFarFirst(BeyondDotDrawItem* items, size_t count) {
  for (size_t i = 1; i < count; ++i) {
    const BeyondDotDrawItem key = items[i];
    size_t j = i;
    while (j > 0 && items[j - 1].dist_sq < key.dist_sq) {
      items[j] = items[j - 1];
      --j;
    }
    items[j] = key;
  }
}

void drawUnitedFlightLabels(const services::adsb::Aircraft* planes,const AircraftDrawItem* items,size_t item_count,
                            const BeyondDotDrawItem* dots,size_t dot_count){
  struct Label{char hex[7]={},text[12]={};LabelRect rect{};int tx=0,ty=0;bool placed=false;};
  static Label previous[10];static unsigned previous_count=0;static LabelLayout layout;
  Label labels[10];unsigned count=0;layout.reset();
  layout.reserve({102,106,36,25}); // Airport name and center symbol.
  for(size_t i=0;i<item_count;++i)layout.reserve({items[i].x-8,items[i].y-8,17,17});
  for(size_t i=0;i<dot_count;++i)layout.reserve({dots[i].x-5,dots[i].y-5,11,11});
  auto collect=[&](const services::adsb::Aircraft& plane,int x,int y){
    if(count>=10 || plane.is_other_airline)return;
    auto& l=labels[count];
    if(!formatUnitedFlightLabel(plane.callsign,l.text,sizeof(l.text)))return;
    std::strncpy(l.hex,plane.hex,6);l.tx=x;l.ty=y;++count;
  };
  for(size_t i=0;i<item_count;++i)collect(planes[items[i].index],items[i].x,items[i].y);
  for(size_t i=0;i<dot_count;++i)collect(planes[dots[i].index],dots[i].x,dots[i].y);
  // Stable identity ordering limits reshuffling as targets pass each other.
  std::sort(labels,labels+count,[](const Label& a,const Label& b){return std::strcmp(a.hex,b.hex)<0;});
  s_draw->setFont(&fonts::Font0);s_draw->setTextSize(1);
  for(unsigned i=0;i<count;++i){auto& l=labels[i];const LabelRect* old=nullptr;
    for(unsigned j=0;j<previous_count;++j)if(previous[j].placed && std::strcmp(previous[j].hex,l.hex)==0){old=&previous[j].rect;break;}
    l.placed=layout.place(s_draw->textWidth(l.text)+4,s_draw->fontHeight()+4,l.tx,l.ty,l.rect,old);
  }
  // Connectors first; opaque label backgrounds keep all text unobscured.
  for(unsigned i=0;i<count;++i){const auto& l=labels[i];if(!l.placed)continue;
    const int ex=std::max(l.rect.x,std::min(l.tx,l.rect.x+l.rect.w-1));
    const int ey=std::max(l.rect.y,std::min(l.ty,l.rect.y+l.rect.h-1));
    const float dx=ex-l.tx,dy=ey-l.ty,length=std::sqrt(dx*dx+dy*dy);
    if(length>8)s_draw->drawLine(l.tx+std::lround(dx*7/length),l.ty+std::lround(dy*7/length),ex,ey,logicalColor(100,115,135));
  }
  s_draw->setTextDatum(textdatum_t::top_left);s_draw->setTextColor(radar::kColorLabel,radar::kColorBackground);
  for(unsigned i=0;i<count;++i){const auto& l=labels[i];if(!l.placed)continue;
    s_draw->fillRect(l.rect.x,l.rect.y,l.rect.w,l.rect.h,radar::kColorBackground);
    s_draw->drawString(l.text,l.rect.x+2,l.rect.y+2);
  }
  std::copy(labels,labels+count,previous);previous_count=count;
}

void drawAircraft() {
  initLabelMetrics();

  // Snapshot under the adsb lock (the fetch may run on another thread).
  static services::adsb::Aircraft planes[services::adsb::kMaxAircraft];
  unsigned long base_ms = 0;
  bool cached=false;
  const size_t n = services::adsb::snapshotAircraft(
      planes, services::adsb::kMaxAircraft, &base_ms,&cached);
  s_feed_snapshot_ms=base_ms;
  if(!s_feed_wait_since)s_feed_wait_since=millis();

  const auto center=services::location::snapshot();
  if(s_history.setCenter(center.lat,center.lon)){
    s_feed_wait_since=millis();
    services::trail_store::restore(center.hub_index,s_history);
    s_history_update_ms=0;
  }
  services::adsb::visitTrailFixes([](const services::adsb::TrailFix& f,uint8_t hub,void* context){
    auto& history=*static_cast<trails::History*>(context);const uint32_t now=millis();
    char hex[7];snprintf(hex,sizeof(hex),"%06lx",static_cast<unsigned long>(f.hex&0xffffff));
    history.record(hex,services::adsb::fixLatitude(hub,f),services::adsb::fixLongitude(hub,f),
                   now-services::adsb::fixAgeMs(f.tick,now),now,static_cast<uint8_t>(f.hex>>24),f.altitude_ft);
  },&s_history,&s_history_update_ms);

  AircraftDrawItem items[services::adsb::kMaxAircraft];
  BeyondDotDrawItem dots[services::adsb::kMaxAircraft];
  size_t draw_count = 0;
  size_t dot_count = 0;
  services::adsb::OtherAirlineCounts united_counts{};

  for (size_t i = 0; i < n; ++i) {
    if(base_ms && millis()-base_ms>120000)continue;
    if(planes[i].is_other_airline && !s_other_visible)continue;
    // Dead-reckoned position for smooth motion between fetches.
    float lat = 0.0f;
    float lon = 0.0f;
    extrapolatedLatLon(planes[i], base_ms, &lat, &lon);

    float dx_km = 0.0f;
    float dy_km = 0.0f;
    float dist_km = 0.0f;
    offsetKmFromCenter(lat, lon, &dx_km, &dy_km, &dist_km);

    if (isInsideOuterRingKm(dist_km)) {
      int x = 0;
      int y = 0;
      latLonToScreen(lat, lon, &x, &y);
      items[draw_count].index = i;
      items[draw_count].x = x;
      items[draw_count].y = y;
      items[draw_count].dist_sq = distSqFromCenter(x, y);
      if(!planes[i].is_other_airline)united_counts.add(planes[i].trend);
      ++draw_count;
      continue;
    }

    int dot_x = 0;
    int dot_y = 0;
    if (!beyondRingEdgeDotFromLatLon(lat, lon, &dot_x, &dot_y)) {
      continue;
    }
    dots[dot_count].index=static_cast<uint8_t>(i);
    dots[dot_count].heading=planes[i].nose_deg;
    dots[dot_count].other=planes[i].is_other_airline;
    dots[dot_count].trend = planes[i].trend;
    dots[dot_count].x = dot_x;
    dots[dot_count].y = dot_y;
    dots[dot_count].dist_sq = distSqFromCenter(dot_x, dot_y);
    if(!planes[i].is_other_airline)united_counts.add(planes[i].trend);
    ++dot_count;
  }

  drawHistoryTrails(planes,n,base_ms);
  for (size_t d=0; d<draw_count; ++d) {
    drawHistoryConnection(planes[items[d].index],items[d].x,items[d].y,base_ms);
  }
  // Trail-only mode hides aircraft triangles, rim dots and their data tags.
  // The history collection and recent-fix connections continue in both modes.
  const auto trail_count=services::adsb::otherAirlineCounts();


  sortBeyondDotsFarFirst(dots, dot_count);
  for (size_t d = 0; d < dot_count; ++d) {
    if(dots[d].other)drawOtherHeadingMarker(dots[d].x,dots[d].y,dots[d].heading,trendColor(dots[d].trend));
    else drawBeyondRingDot(dots[d].x,dots[d].y,dots[d].trend);
  }

  sortDrawItemsFarFirst(items, draw_count);
  for (size_t d = 0; d < draw_count; ++d) {
    const size_t i = items[d].index;
    const int x = items[d].x;
    const int y = items[d].y;
    const auto trend=planes[i].trend;
    if(planes[i].is_other_airline)drawOtherHeadingMarker(x,y,planes[i].nose_deg,trendColor(trend));
    else drawHeadingTriangle(x,y,planes[i].nose_deg,trendColor(trend));
  }
  if(showUnitedFlightLabels(draw_count+dot_count))
    drawUnitedFlightLabels(planes,items,draw_count,dots,dot_count);

  drawCounts(united_counts,trail_count,base_ms,cached);
}

void applyCardinalStyle() {
  if (s_cardinal_use_vlw) {
    displayFontSetSmoothSize(*s_draw, s_cardinal_vlw_size);
  } else {
    displayFontSetBitmap(*s_draw, s_cardinal_gfx);
  }
}

void applyScaleStyle() {
  if (s_scale_use_vlw) {
    displayFontSetSmoothSize(*s_draw, s_scale_vlw_size);
  } else {
    displayFontSetBitmap(*s_draw, s_scale_gfx);
  }
}

void drawCardinalLabel(const char* text, int x, int y, textdatum_t datum) {
  applyCardinalStyle();
  s_draw->setTextDatum(datum);
  s_draw->setTextColor(radar::kColorLabel, radar::kColorBackground);
  s_draw->drawString(text, x, y);
}

void drawScaleLabelWithBackground(const char* text, int x, int y) {
  applyScaleStyle();
  s_draw->setTextDatum(textdatum_t::middle_right);

  const int tw = s_draw->textWidth(text);
  const int th = s_draw->fontHeight();
  constexpr int kPadX = 3;
  constexpr int kPadY = 2;

  const int left = x - tw - kPadX;
  const int top = y - th / 2 - kPadY;

  s_draw->fillRect(left, top, tw + kPadX * 2, th + kPadY * 2,
                   radar::kColorBackground);
  s_draw->setTextColor(radar::kColorGrid, radar::kColorBackground);
  s_draw->drawString(text, x, y);
}

void drawGridRing(int cx, int cy, int r, uint16_t color) {
  if (r <= 0) {
    return;
  }
  const int thickness =
      std::max(1, static_cast<int>(radar::kGridStrokeHalfWidth * 2.0f));
  for (int i = 0; i < thickness && r - i > 0; ++i) {
    s_draw->drawCircle(cx, cy, r - i, color);
  }
}

// Offline Natural Earth maps: water fill plus shoreline/river strokes.
// Compact spans avoid a second framebuffer and costly polygon scans.
void drawShoreline(){
  const auto hub=services::location::snapshot().hub_index;
  const auto& map=data::hub_water::kMaps[hub];
  const uint16_t water=logicalColor(12,32,48),shore=logicalColor(56,80,96);
  for(unsigned i=0;i<map.count;++i){
    const auto& span=data::hub_water::kSpans[map.offset+i];
    s_draw->drawFastHLine(span.x,span.y,span.length,span.kind==1?water:shore);
  }
}

void drawCenterDot(int cx, int cy) {
  s_draw->fillSmoothCircle(cx, cy, radar::kCenterDotRadius, radar::kColorCenter);
}

void drawCardinalLabels() {
  const int cx = radar::kCenterX;
  const int cy = radar::kCenterY;
  const int edge = radar::kSize - 1;

  drawCardinalLabel("N", cx, radar::kCardinalNorthOffsetY, textdatum_t::top_center);
  // North only: the shoreline and center establish orientation.
}

int scaleLabelAnchorX(int cx, int outer_radius) {
  return cx + outer_radius - radar::kScaleGapFromOuterRing;
}

void drawScaleLabel(int cx, int cy, int outer_radius) {
  char scale_label[12];
  radar::formatCurrentRing3Label(scale_label, sizeof(scale_label));
  // Full-size bitmap type stays crisp on240px and is drawn above trail strokes.
  s_draw->setFont(&fonts::Font2);
  s_draw->setTextSize(1);
  const int width=s_draw->textWidth(scale_label)+10;
  s_draw->fillRect(cx-width/2,219,width,19,radar::kColorBackground);
  s_draw->setTextColor(logicalColor(255,255,255),radar::kColorBackground);
  s_draw->setTextDatum(textdatum_t::bottom_center);
  s_draw->drawString(scale_label,cx,236);
}

template <typename Gfx>
void drawStaticGrid(Gfx& gfx) {
  initLabelMetrics();
  const DrawScope scope(gfx);
  displayFontEnsureLoaded(gfx);
  const int cx = radar::kCenterX;
  const int cy = radar::kCenterY;
  const int grid_r = radar::kGridOuterRadius;

  gfx.fillScreen(radar::kColorBackground);
  drawShoreline();
  s_draw->drawCircle(cx,cy,grid_r/2,radar::kColorGrid);
  runway::drawLargeAirportRunways(gfx);
  drawCenterDot(cx, cy);
  drawCardinalLabels();
  drawScaleLabel(cx, cy, grid_r);
  gfx.setFont(&fonts::Font2);
  gfx.setTextSize(1);
  gfx.setTextColor(radar::kColorLabel,radar::kColorBackground);
  gfx.setTextDatum(textdatum_t::top_center);
  gfx.drawString(services::location::hubCode(),cx,18);
  gfx.setTextDatum(textdatum_t::top_left);
}

bool ensureFrameSprite() {
  if (s_frame_ready) {
    return true;
  }
  s_frame.setColorDepth(lgfx::color_depth_t::rgb332_1Byte);
  if (!s_frame.createSprite(radar::kSize, radar::kSize)) {
    Serial.println("radar: frame sprite alloc failed");
    return false;
  }
  s_frame_ready = true;
  return true;
}

void drawAirlinePicker(lgfx::LovyanGFX& gfx){
 gfx.fillScreen(radar::kColorBackground);
 gfx.setTextDatum(textdatum_t::middle_center);gfx.setTextSize(1);
 gfx.setTextColor(radar::kColorLabel,radar::kColorBackground);gfx.setFont(&fonts::Font2);
 gfx.drawString("CHOOSE AIRLINE",120,42);
 const auto& airline=services::focus::kAirlines[s_airline_candidate];
 gfx.setTextColor(logicalColor(255,205,60),radar::kColorBackground);gfx.setFont(&fonts::Font4);
 gfx.drawString(airline.code,120,84);gfx.setFont(&fonts::Font2);gfx.drawString(airline.name,120,116);
 gfx.setTextColor(radar::kColorLabel,radar::kColorBackground);
 gfx.drawString("1 click: next",120,151);gfx.drawString("2 clicks: save",120,173);
 gfx.drawString("3 clicks: cancel",120,195);gfx.setFont(&fonts::Font0);
 gfx.drawString("Save restarts radar",120,218);gfx.setTextDatum(textdatum_t::top_left);
}

void drawColorKey(lgfx::LovyanGFX& gfx) {
  const DrawScope scope(gfx);
  gfx.fillScreen(radar::kColorBackground);
  gfx.setFont(&fonts::Font2);
  gfx.setTextSize(1);
  gfx.setTextColor(radar::kColorLabel, radar::kColorBackground);
  gfx.setTextDatum(textdatum_t::middle_center);
  gfx.drawString("COLOR KEY",120,26);
  const services::adsb::AltitudeTrend trends[]={services::adsb::AltitudeTrend::Descending,
      services::adsb::AltitudeTrend::Climbing,services::adsb::AltitudeTrend::Unknown};
  const char* trend_labels[]={"Descending / arriving*","Climbing / departing*","No clear trend / data"};
  gfx.setFont(&fonts::Font0);
  for(int row=0;row<3;++row){
    const int y=56+row*23;
    gfx.fillTriangle(42,y-5,38,y+4,46,y+4,trendColor(trends[row]));
    gfx.setTextColor(radar::kColorLabel,radar::kColorBackground);
    gfx.setTextDatum(textdatum_t::middle_left);
    gfx.drawString(trend_labels[row],57,y);
  }
  gfx.setTextDatum(textdatum_t::middle_center);
  gfx.drawString("2/20; majority, tie: latest",120,116);
  gfx.drawString("FILTER: 1,000-30,000 AGL~",120,127);
  gfx.drawString("TRAILS: LAST ALTITUDE",120,141);
  const char* labels[]={"Blue: <2,000 AGL","Gold: >10,000 MSL","Level / unknown: white"};
  for(int row=0;row<3;++row){
    const int y=158+row*17;
    gfx.drawWideLine(40,y,52,y,1.5f,trailTrendColor(trends[row]));
    gfx.setTextDatum(textdatum_t::middle_left);
    gfx.drawString(labels[row],62,y);
  }
  gfx.setTextDatum(textdatum_t::middle_center);
  gfx.drawString("2 clicks: OA hollow arrows",120,207);
  gfx.drawString("30s yellow; >60s red",120,219);
  gfx.drawString("adsb.fi",120,230);
}

// Double-buffered frame: composite the grid AND aircraft into the off-screen
// sprite, then blit it to the panel in a single pushSprite. Because the panel
// is updated in one pass, labels never show an erase/redraw gap — no flicker.
void drawFeedAgeRing(){
  const uint32_t baseline=s_feed_snapshot_ms?s_feed_snapshot_ms:s_feed_wait_since;
  if(!baseline)return;
  const auto status=feedStatus(millis()-baseline);
  if(status==FeedStatus::Fresh)return;
  const auto color=status==FeedStatus::Stale?logicalColor(255,0,0):logicalColor(255,220,0);
  for(int radius=117;radius<=119;++radius)s_draw->drawCircle(120,120,radius,color);
}

void renderFrame() {
  if(s_airline_picker_visible){drawAirlinePicker(s_frame);s_frame.pushSprite(0,0);return;}
  if (s_legend_visible) {
    drawColorKey(s_frame);
    s_frame.pushSprite(0, 0);
    return;
  }
  drawStaticGrid(s_frame);  // opens its own DrawScope(s_frame)
  {
    const DrawScope scope(s_frame);
    drawAircraft();
    drawScaleLabel(radar::kCenterX,radar::kCenterY,radar::kGridOuterRadius);
    drawFeedAgeRing();
  }
  s_frame.pushSprite(0, 0);
  tft.setTextDatum(textdatum_t::top_left);
}

}  // namespace

void radarDisplayUnitedSplash() {
  tft.fillScreen(logicalColor(0,12,34));
  const uint16_t white=logicalColor(255,255,255);
  if(services::focus::selected!=0){
    const auto& map=data::airline_splash::kMaps[services::focus::selected-1];
    for(unsigned i=0;i<map.count;++i){
      const auto& s=data::airline_splash::kSpans[map.offset+i];const auto c=s.color;
      tft.drawFastHLine(s.x,s.y,s.length,logicalColor(((c>>5)&7)*255/7,((c>>2)&7)*255/7,(c&3)*255/3));
    }
    tft.setTextSize(1);tft.setTextDatum(textdatum_t::middle_center);
    tft.setTextColor(logicalColor(16,38,61));tft.setFont(&fonts::Font2);
    tft.drawString("AIRLINE RADAR",120,195);tft.setTextDatum(textdatum_t::top_left);return;
  }
  // United logo for the United focus.
  tft.fillRect(42,30,156,156,logicalColor(0,50,160));
  for(const auto& span:data::united_splash::kSpans){
    tft.drawFastHLine(42+span.x*2,30+span.y*2,span.length*2,white);
    tft.drawFastHLine(42+span.x*2,31+span.y*2,span.length*2,white);
  }
  tft.setTextSize(1);tft.setTextDatum(textdatum_t::middle_center);
  tft.setTextColor(white);tft.setFont(&fonts::Font4);tft.drawString("UNITED",120,210);
  tft.setTextDatum(textdatum_t::top_left);
}

void radarDisplayDraw() {
  initPalette();
  initLabelMetrics();

  if (ensureFrameSprite()) {
    renderFrame();
    return;
  }

  // Fallback when the sprite can't be allocated: draw straight to the panel.
  if(s_airline_picker_visible){drawAirlinePicker(tft);return;}
  if (s_legend_visible) { drawColorKey(tft); return; }
  const DrawScope scope(tft);
  drawStaticGrid(tft);
  drawAircraft();
  drawScaleLabel(radar::kCenterX,radar::kCenterY,radar::kGridOuterRadius);
    drawFeedAgeRing();
  tft.setTextDatum(textdatum_t::top_left);
}

bool radarDisplayMarkersVisible() { return s_other_visible; }
void radarDisplayToggleMarkers() { s_other_visible = !s_other_visible; }

void radarDisplayAirlinePickerShow(unsigned candidate){s_airline_candidate=candidate<6?candidate:0;s_airline_picker_visible=true;}
void radarDisplayAirlinePickerHide(){s_airline_picker_visible=false;}
bool radarDisplayLegendVisible() { return s_legend_visible; }
void radarDisplayToggleLegend() { s_legend_visible = !s_legend_visible; }

void radarDisplayRefreshAircraft() {
  initPalette();

  if (ensureFrameSprite()) {
    renderFrame();
    return;
  }

  radarDisplayDraw();
}

}  // namespace ui
