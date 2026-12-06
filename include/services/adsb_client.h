#pragma once

#include <cstddef>
#include <cstdint>
#include "services/ord_route.h"
#include "services/altitude_trend.h"
#include "services/trail_fix.h"
#include "services/other_airline_trends.h"

namespace services::adsb {

struct Aircraft {
  float lat;
  float lon;
  float nose_deg;
  float track_deg;
  float gs_knots;
  float altitude_ft; // Estimated AGL, used for visibility and trail colors.
  float trend_altitude_ft; // Original pressure altitude for climb/descent only.
  bool is_other_airline = false;
  bool arrival_blue = false; // Latest estimated AGL below2000.
  bool departure_green = false; // Latest corrected MSL above10000 (unless blue qualifies).
  uint8_t altitude_source = 0;
  AltitudeTrend trend = AltitudeTrend::Unknown;
  /** Age of the position fix at fetch time (ms), from the feed's seen_pos.
   *  Added to the elapsed time when dead-reckoning so the drawn position
   *  reflects the estimated current location, not the already-stale fix. */
  uint32_t pos_age_ms;
  routes::Direction direction = routes::Direction::Unknown;
  char hex[7];
  char callsign[9];
  char type[5];
  char alt[12];
};

constexpr size_t kMaxAircraft = 64;
constexpr size_t kMaxTrailAircraft = 256;
using TrailVisitor=void(*)(const TrailFix&,uint8_t hub,void*);
void visitTrailFixes(TrailVisitor visitor,void* context,unsigned long* last_update);
void restoreHub(uint8_t hub);

/** Create the internal lock. Call once before any fetch/snapshot. */
void init();
/** Clear targets/trends when switching radar centers. */
void clear();

/**
 * Copy the current aircraft into `out` (up to `max_out`) and report the fetch
 * timestamp, all under a lock — safe to call from a different thread than the
 * one running fetchUpdate(). Returns the number copied.
 */
size_t snapshotAircraft(Aircraft* out, size_t max_out,
                        unsigned long* out_last_update_ms,bool* out_cached=nullptr);

OtherAirlineCounts otherAirlineCounts();
size_t aircraftCount();
const Aircraft* aircraftList();

/**
 * millis() timestamp of the last successful fetch (0 before the first). The
 * stored lat/lon are the values as of this time; callers can dead-reckon
 * newer positions from track_deg/gs_knots and the elapsed time.
 */
unsigned long lastUpdateMs();

/** Hook invoked during long HTTP I/O (e.g. wifiLoop). Optional. */
using PollFn = void (*)();
void setPollFn(PollFn fn);

/** Fetch aircraft within fetch_radius_km of center_lat/lon from adsb.fi. */
bool fetchUpdate(double center_lat, double center_lon, float fetch_radius_km);
/** Fetch and cache a hub, publishing live markers only if it is selected. */
bool fetchHub(uint8_t hub_index,float fetch_radius_km);

}  // namespace services::adsb
