// Estimates above-ground altitude from pressure-corrected MSL altitude and offline terrain.
#pragma once
#include <cmath>
#include <cstdint>
#include <algorithm>
#include "data/hub_terrain.h"
#include "services/united_hubs.h"
namespace services::agl {
// ISA pressure-height conversion with local altimeter setting (QNH).
inline float correctedMslFeet(float pressure_feet,float qnh_hpa){
 if(!std::isfinite(pressure_feet) || !std::isfinite(qnh_hpa) || qnh_hpa<870 || qnh_hpa>1085)return NAN;
 constexpr float scale_m=44330.77f;
 return (scale_m-(scale_m-pressure_feet*.3048f)*std::pow(1013.25f/qnh_hpa,.1902632f))/.3048f;
}
inline float terrainFeet(uint8_t hub,float lat,float lon){
 if(hub>=hubs::kHubCount || !std::isfinite(lat) || !std::isfinite(lon))return NAN;
 const auto& h=hubs::kHubs[hub];
 const float x=50+(lon-h.lon)*111*std::cos(h.lat*.01745329252)/2,y=50-(lat-h.lat)*111/2;
 if(x<0 || y<0 || x>100 || y>100)return NAN;
 const unsigned ix=std::min(99u,static_cast<unsigned>(x)),iy=std::min(99u,static_cast<unsigned>(y));
 const float fx=x-ix,fy=y-iy;const auto* p=data::hub_terrain::kMeters[hub];
 const float a=p[iy*101+ix]*(1-fx)+p[iy*101+ix+1]*fx;
 const float b=p[(iy+1)*101+ix]*(1-fx)+p[(iy+1)*101+ix+1]*fx;
 return (a*(1-fy)+b*fy)/.3048f;
}
inline float estimateFeet(uint8_t hub,float lat,float lon,float pressure_feet,float qnh_hpa){
 return correctedMslFeet(pressure_feet,qnh_hpa)-terrainFeet(hub,lat,lon);
}
}
