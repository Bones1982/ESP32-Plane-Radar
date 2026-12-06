#pragma once
#include <cmath>
#include <cstdint>
namespace services::adsb {
// Observation memory for the current flight, shared across overlapping hub views.
class DepartureHistory {
 struct Entry {uint32_t id=0,at=0,start_at=0,low_at=0;bool low=false,started_high=false;};
 Entry entries_[128];
 public:
 static constexpr uint32_t kWindowMs=45u*60u*1000u;
 bool report(uint32_t id,bool ground,float agl,float msl,uint32_t now,bool* arrival_blue=nullptr){
  if(arrival_blue)*arrival_blue=false;
  if(!id)return false;
  Entry* e=nullptr;
  for(auto& v:entries_)if(v.id==id){e=&v;break;}
  if(ground){if(e)*e=Entry{};return false;}
  if(!std::isfinite(agl)||!std::isfinite(msl))return false;
  if(!e){e=&entries_[0];for(auto& v:entries_){if(!v.id){e=&v;break;}if(now-v.at>now-e->at)e=&v;}*e=Entry{};e->id=id;e->started_high=msl>8000;e->start_at=now;}
  if(now-e->at>kWindowMs){e->low=false;e->started_high=msl>8000;e->start_at=now;}
  e->at=now;
  if(e->low && now-e->low_at>kWindowMs)e->low=false;
  if(agl<3000){e->low=true;e->low_at=now;}
  if(arrival_blue)*arrival_blue=e->started_high && now-e->start_at<=kWindowMs && agl<3000;
  return e->low && msl>8000;
 }
};
}
