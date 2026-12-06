#include "services/agl.h"
#include "services/aircraft_filter.h"
#include "services/airline_trail_filter.h"
#include "services/altitude_trend.h"
#include <cassert>
#include <cmath>
int main(){
 using namespace services;
 assert(std::fabs(agl::correctedMslFeet(10000,1013.25)-10000)<.1f);
 assert(agl::correctedMslFeet(5000,1035)>5500);
 assert(agl::correctedMslFeet(5000,990)<4500);
 assert(std::isnan(agl::correctedMslFeet(5000,0)));
 assert(std::isnan(agl::terrainFeet(7,42,-88)));
 assert(std::isnan(agl::terrainFeet(0,0,0)));
 for(unsigned i=0;i<hubs::kHubCount;++i){
  const auto& h=hubs::kHubs[i];const float ground=agl::terrainFeet(i,h.lat,h.lon);
  assert(std::isfinite(ground) && ground>=0);
  assert(std::fabs(agl::estimateFeet(i,h.lat,h.lon,10000,1013.25)-(10000-ground))<.1f);
  assert(std::fabs(agl::estimateFeet(i,h.lat,h.lon,ground,1013.25))<.1f);
  const float low=agl::estimateFeet(i,h.lat,h.lon,ground+900,1013.25);
  const float high=agl::estimateFeet(i,h.lat,h.lon,ground+1100,1013.25);
  assert(!adsb::showUnitedMainline("UAL123",false,true,low,1000,30000));
  assert(adsb::showUnitedMainline("UAL123",false,true,high,1000,30000));
 }
 assert(agl::terrainFeet(5,39.86f,-105.5f)>agl::terrainFeet(5,hubs::kHubs[5].lat,hubs::kHubs[5].lon)+1000);
 assert(agl::terrainFeet(3,37.6f,-123)<1); // ocean height, not sea-floor depth
 // Level pressure altitude over changing terrain must not create a climb/descent triangle.
 adsb::AltitudeTrends trends;
 for(unsigned i=0;i<10;++i)assert(trends.report("abc123",10000,1,1000+i*5000)==adsb::AltitudeTrend::Unknown);
}
