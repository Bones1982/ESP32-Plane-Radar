// Maintains compact rolling trail samples, aging and last known colors.
#pragma once
#include <cmath>
#include <cstdint>
#include <cstring>
namespace ui::trails {
constexpr unsigned kTrackCount=256,kPointCount=61,kPoolSize=2048;
constexpr uint16_t kNoPoint=0xffff;
constexpr uint32_t kLifetimeMs=1800000,kSampleMs=30000;
struct Point {int16_t lat_e4,lon_e4;uint16_t tick,altitude_ft;};
inline uint32_t ageMs(const Point& p,uint32_t now){return static_cast<uint16_t>((now>>10)-p.tick)*1024u;}
inline bool startsSegment(const Point& p){return p.altitude_ft&0x8000;}
inline uint16_t altitudeFeet(const Point& p){return p.altitude_ft&0x7fff;}
struct Track{
 char hex[7]={};uint8_t direction=0;
 uint16_t head=kNoPoint,tail=kNoPoint,count=0;
 uint32_t last_seen=0,last_fix=0;
};
struct Node{Point point{};uint16_t next=kNoPoint;};
class History{
 public:
 History(){reset();}
 bool setCenter(float lat,float lon){if(lat==center_lat_ && lon==center_lon_)return false;
  center_lat_=lat;center_lon_=lon;reset();return true;}
 float latitude(const Point& p)const{return center_lat_+p.lat_e4*.0001f;}
 float longitude(const Point& p)const{return center_lon_+p.lon_e4*.0001f;}
 const Track* tracks()const{return tracks_;}
 void setTrailTrend(const char* hex,uint8_t trend){for(auto& t:tracks_)if(t.count && std::strcmp(t.hex,hex)==0){t.direction=(t.direction&1)|((trend&3)<<1);return;}}
 const Node& node(uint16_t i)const{return nodes_[i];}
 const Point& pointAt(const Track& t,unsigned i)const{uint16_t n=t.head;while(i-- && n!=kNoPoint)n=nodes_[n].next;return nodes_[n].point;}
 void record(const char* hex,float lat,float lon,uint32_t fix_ms,uint32_t now,uint8_t direction=0,uint16_t altitude=1000){
  if(!hex || !*hex || !std::isfinite(lat) || !std::isfinite(lon) || now-fix_ms>120000)return;
  const float qlat=(lat-center_lat_)*10000,qlon=(lon-center_lon_)*10000;
  if(std::fabs(qlat)>32766 || std::fabs(qlon)>32766)return;
  Track* t=nullptr;
  for(auto& item:tracks_)if(item.count && std::strcmp(item.hex,hex)==0){t=&item;break;}
  if(!t){
   for(auto& item:tracks_)if(!item.count || now-item.last_seen>kLifetimeMs){t=&item;break;}
   if(!t){t=&tracks_[0];for(auto& item:tracks_)if(now-item.last_seen>now-t->last_seen)t=&item;}
   release(*t);*t=Track{};std::strncpy(t->hex,hex,6);
  }
  bool segment=false;
  if(t->count){
   if(static_cast<int32_t>(fix_ms-t->last_fix)<static_cast<int32_t>(kSampleMs))return;
   const auto& p=nodes_[t->tail].point;
   const float dx=(lon-longitude(p))*111*std::cos(center_lat_*.01745329252f),dy=(lat-latitude(p))*111;
   segment=fix_ms-t->last_fix>180000 || dx*dx+dy*dy>400;
  }
  while(t->count && (t->count>=kPointCount || ageMs(nodes_[t->head].point,now)>kLifetimeMs+1024))dropHead(*t);
  const uint16_t slot=allocate(now);
  nodes_[slot].point={static_cast<int16_t>(std::lround(qlat)),static_cast<int16_t>(std::lround(qlon)),
                     static_cast<uint16_t>(fix_ms>>10),static_cast<uint16_t>((altitude&0x7fff)|(segment?0x8000:0))};
  nodes_[slot].next=kNoPoint;
  if(t->count)nodes_[t->tail].next=slot;else t->head=slot;
  t->tail=slot;++t->count;t->last_fix=fix_ms;t->last_seen=now;t->direction=(direction&6)?direction:static_cast<uint8_t>((direction&1)|(t->direction&6));
 }
 const Track* find(const char* hex)const{for(const auto& t:tracks_)if(t.count && std::strcmp(t.hex,hex)==0)return &t;return nullptr;}
 private:
 void reset(){for(auto& t:tracks_)t=Track{};for(unsigned i=0;i<kPoolSize;++i)nodes_[i].next=i+1<kPoolSize?i+1:kNoPoint;free_=0;}
 void dropHead(Track& t){if(!t.count)return;const auto n=t.head;t.head=nodes_[n].next;nodes_[n].next=free_;free_=n;--t.count;if(!t.count)t.tail=kNoPoint;}
 void release(Track& t){while(t.count)dropHead(t);}
 uint16_t allocate(uint32_t now){
  if(free_==kNoPoint){Track* oldest=nullptr;uint32_t age=0;
   for(auto& t:tracks_)if(t.count){const auto a=ageMs(nodes_[t.head].point,now);if(!oldest || a>age){oldest=&t;age=a;}}
   if(oldest)dropHead(*oldest);
  }
  const auto n=free_;free_=nodes_[n].next;return n;
 }
 float center_lat_=0,center_lon_=0;uint16_t free_=0;
 Track tracks_[kTrackCount];Node nodes_[kPoolSize];
};
static_assert(sizeof(History)<35000,"Bound trail history memory for TLS headroom");
}
