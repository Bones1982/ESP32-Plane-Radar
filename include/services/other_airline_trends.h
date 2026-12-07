// Accumulates blue, gold and unknown counts for non-focus airliners.
#pragma once
#include "services/altitude_trend.h"
#include <algorithm>
namespace services::adsb {
// A bounded background cache shared by hubs. ICAO identity follows the aircraft
// across overlapping views. Never count the same position report twice.
class OtherAirlineTrends {
 struct Entry {uint32_t hex=0,at=0;TrendWindow history;AltitudeTrend trend=AltitudeTrend::Unknown;};
 Entry entries_[256];
 public:
 AltitudeTrend report(uint32_t hex,float pressure_ft,uint32_t sample_ms){
  if(!hex || !std::isfinite(pressure_ft))return AltitudeTrend::Unknown;
  Entry* e=nullptr;
  for(auto& item:entries_)if(item.hex==hex){e=&item;break;}
  if(!e){e=&entries_[0];for(auto& item:entries_){if(!item.hex){e=&item;break;}if(sample_ms-item.at>sample_ms-e->at)e=&item;}*e=Entry{};e->hex=hex;}
  if(e->history.count && static_cast<int32_t>(sample_ms-e->at)<1000)return e->trend;
  if(e->history.count && sample_ms-e->at>120000)e->history=TrendWindow{};
  e->at=sample_ms;e->trend=e->history.report(pressure_ft);
  return e->trend;
 }
};
struct OtherAirlineCounts {
 unsigned descending=0,climbing=0,unknown=0;
 void add(AltitudeTrend trend){if(trend==AltitudeTrend::Descending)++descending;else if(trend==AltitudeTrend::Climbing)++climbing;else ++unknown;}
 unsigned total()const{return descending+climbing+unknown;}
};
}
