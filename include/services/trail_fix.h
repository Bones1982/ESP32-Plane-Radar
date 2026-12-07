// Defines the compact position record passed from the feed to trail storage.
#pragma once
#include <cstdint>
#include <cmath>
#include <cstdlib>
#include "services/united_hubs.h"
namespace services::adsb {
struct TrailFix{int16_t lat_e4,lon_e4;uint16_t altitude_ft,tick;uint32_t hex;};
static_assert(sizeof(TrailFix)==12,"Compact airline fixes");
inline uint32_t fixAgeMs(uint16_t tick,uint32_t now){return static_cast<uint16_t>((now>>10)-tick)*1024u;}
inline float fixLatitude(uint8_t hub,const TrailFix& f){return hubs::kHubs[hub].lat+f.lat_e4*.0001f;}
inline float fixLongitude(uint8_t hub,const TrailFix& f){return hubs::kHubs[hub].lon+f.lon_e4*.0001f;}
inline TrailFix makeTrailFix(uint8_t hub,float lat,float lon,float altitude,uint32_t ms,const char* hex,bool united=false){
 return {static_cast<int16_t>(std::lround((lat-hubs::kHubs[hub].lat)*10000)),
         static_cast<int16_t>(std::lround((lon-hubs::kHubs[hub].lon)*10000)),
         static_cast<uint16_t>(altitude),static_cast<uint16_t>(ms>>10),static_cast<uint32_t>(std::strtoul(hex,nullptr,16))|(united?0x01000000u:0)};
}
}
