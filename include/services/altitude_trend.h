// Classifies recent vertical movement using changes between the last twenty altitude reports.
#pragma once
#include <cmath>
#include <cstdint>
#include <cstring>
namespace services::adsb {
enum class AltitudeTrend : uint8_t { Unknown, Descending, Climbing };
constexpr unsigned kTrendReadings=20;
constexpr unsigned kTrendChanges=2;
inline AltitudeTrend chooseAltitudeTrend(unsigned down,unsigned up,AltitudeTrend latest){
 if(down<kTrendChanges && up<kTrendChanges)return AltitudeTrend::Unknown;
 if(down>up)return AltitudeTrend::Descending;
 if(up>down)return AltitudeTrend::Climbing;
 return latest; // Non-flat tie follows the most recent unequal reading.
}
// Twenty readings need only nineteen direction changes, stored as two-bit values.
// This retains exact comparison behavior without keeping twenty float altitudes.
struct TrendWindow {
 uint64_t changes=0;float last=0;uint8_t count=0;
 AltitudeTrend report(float feet){
  if(count){
   const unsigned change=feet<last?1:feet>last?2:0;
   changes=((changes<<2)|change)&((uint64_t(1)<<(2*(kTrendReadings-1)))-1);
  }
  last=feet;if(count<kTrendReadings)++count;
  unsigned down=0,up=0;auto latest=AltitudeTrend::Unknown;
  for(unsigned i=0;i+1<count;++i){
   const unsigned change=(changes>>(2*i))&3;
   down+=change==1;up+=change==2;
   if(latest==AltitudeTrend::Unknown && change)latest=change==1?AltitudeTrend::Descending:AltitudeTrend::Climbing;
  }
  return chooseAltitudeTrend(down,up,latest);
 }
};
class AltitudeTrends {
 public:
  AltitudeTrend report(const char* hex,float feet,uint8_t source,uint32_t now) {
    if(!hex || !*hex || !std::isfinite(feet)) return AltitudeTrend::Unknown;
    Entry* e=nullptr;
    for(auto& item:entries_) if(std::strcmp(item.hex,hex)==0){e=&item;break;}
    if(!e) {
      e=&entries_[0];
      for(auto& item:entries_) {
        if(!item.history.count){e=&item;break;}
        if(now-item.at>now-e->at)e=&item;
      }
      *e=Entry{};std::strncpy(e->hex,hex,6);
    }
    if(now-e->at>120000 || e->source!=source)e->history=TrendWindow{};
    e->source=source;e->at=now;
    return e->history.report(feet);

  }
 private:
  struct Entry {char hex[7]={};uint8_t source=0;uint32_t at=0;TrendWindow history;};
  Entry entries_[64];
};
}
