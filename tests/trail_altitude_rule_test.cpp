#include "services/trail_altitude_rule.h"
#include <cassert>
#include <limits>
int main(){using namespace services::adsb;
 assert(trailAltitudeOverride(false,1999,3000)==AltitudeTrend::Descending);
 assert(trailAltitudeOverride(false,2000,10000)==AltitudeTrend::Unknown);
 assert(trailAltitudeOverride(false,2000,10001)==AltitudeTrend::Climbing);
 assert(trailAltitudeOverride(false,1900,11000)==AltitudeTrend::Descending);
 assert(trailAltitudeOverride(true,1000,11000)==AltitudeTrend::Unknown);
 assert(trailAltitudeOverride(false,NAN,11000)==AltitudeTrend::Unknown);
}