// Chooses whole-trail color using latest altitude overrides before the recent movement trend.
#pragma once
#include <cmath>
#include "services/altitude_trend.h"
namespace services::adsb {
inline AltitudeTrend trailAltitudeOverride(bool ground,float agl,float msl){
 if(ground || !std::isfinite(agl) || !std::isfinite(msl))return AltitudeTrend::Unknown;
 if(agl<2000)return AltitudeTrend::Descending;
 if(msl>10000)return AltitudeTrend::Climbing;
 return AltitudeTrend::Unknown;
}
}
