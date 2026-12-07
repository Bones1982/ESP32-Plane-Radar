// Caches bounded aircraft history per airport during the current powered session.
#include "services/trail_store.h"
#include "services/united_hubs.h"
#include <SPIFFS.h>
#include <esp_timer.h>
#include <esp_system.h>
#include <freertos/FreeRTOS.h>
#include <freertos/semphr.h>
#include <algorithm>

namespace services::trail_store {
namespace {
constexpr uint32_t kMagic=0x48554231;
constexpr uint32_t kBucketMs=600000;
struct Header {uint32_t magic,session;uint64_t bucket;};
struct Report {uint32_t ms;float lat,lon;uint16_t altitude;char hex[7];uint8_t pad=0;};
SemaphoreHandle_t lock=nullptr;
bool ready=false;
uint32_t session=0,last_write[hubs::kHubCount]={};
uint64_t bucketNow(){return static_cast<uint64_t>(esp_timer_get_time()/1000)/kBucketMs;}
void pathFor(char* path,size_t size,uint8_t hub,uint64_t bucket){
 snprintf(path,size,"/hub%u-%u.bin",hub,static_cast<unsigned>(bucket%4));
}
}
void begin(){
 lock=xSemaphoreCreateMutex();
 session=esp_random();
 ready=lock && SPIFFS.begin(true);
 Serial.printf("Hub trail storage: %s (30-minute rolling history; fresh boot session)\n",ready?"ready":"unavailable");
}
void append(uint8_t hub,const adsb::TrailFix* planes,size_t count,uint32_t report_ms){
 if(!ready || hub>=hubs::kHubCount || !count)return;
 if(last_write[hub] && report_ms-last_write[hub]<30000)return;
 xSemaphoreTake(lock,portMAX_DELAY);
 const uint64_t bucket=bucketNow();char path[32];pathFor(path,sizeof(path),hub,bucket);
 Header header{};
 auto read=SPIFFS.open(path,FILE_READ);
 const bool reuse=read && read.read(reinterpret_cast<uint8_t*>(&header),sizeof(header))==sizeof(header)
   && header.magic==kMagic && header.session==session && header.bucket==bucket;
 read.close();
 auto file=SPIFFS.open(path,reuse?FILE_APPEND:FILE_WRITE);
 if(file){
  if(!reuse){header={kMagic,session,bucket};file.write(reinterpret_cast<const uint8_t*>(&header),sizeof(header));}
  for(size_t i=0;i<count;++i){
   Report r{};r.ms=report_ms-adsb::fixAgeMs(planes[i].tick,report_ms);r.lat=adsb::fixLatitude(hub,planes[i]);r.lon=adsb::fixLongitude(hub,planes[i]);
   r.altitude=planes[i].altitude_ft;
   snprintf(r.hex,sizeof(r.hex),"%06lx",static_cast<unsigned long>(planes[i].hex&0xffffff));
   r.pad=planes[i].hex>>24;
   file.write(reinterpret_cast<const uint8_t*>(&r),sizeof(r));
  }
  file.close();last_write[hub]=report_ms;
 }
 xSemaphoreGive(lock);
}
void restore(uint8_t hub,ui::trails::History& history){
 if(!ready || hub>=hubs::kHubCount)return;
 xSemaphoreTake(lock,portMAX_DELAY);
 const uint64_t current=bucketNow();const uint32_t now=millis();unsigned restored=0;
 for(int age=3;age>=0;--age){
  if(current<static_cast<unsigned>(age))continue;
  const uint64_t bucket=current-age;char path[32];pathFor(path,sizeof(path),hub,bucket);
  auto file=SPIFFS.open(path,FILE_READ);Header header{};
  if(!file || file.read(reinterpret_cast<uint8_t*>(&header),sizeof(header))!=sizeof(header)
    || header.magic!=kMagic || header.session!=session || header.bucket!=bucket){file.close();continue;}
  Report r{};
  while(file.read(reinterpret_cast<uint8_t*>(&r),sizeof(r))==sizeof(r)){
   r.hex[6]='\0';
   if(now-r.ms<=ui::trails::kLifetimeMs){
    // During replay use the report timestamp as 'now' so valid older fixes
    // pass the normal two-minute freshness guard; rendering still expires them.
    history.record(r.hex,r.lat,r.lon,r.ms,r.ms,r.pad,r.altitude);++restored;
   }
  }
  file.close();
 }
 xSemaphoreGive(lock);
 Serial.printf("Hub %s: restored %u trail reports from last 30 minutes\n",hubs::kHubs[hub].code,restored);
}
namespace {
struct TargetHeader{uint32_t magic,session,stamp;uint16_t count,reserved;};
struct CachedTarget{int16_t lat,lon;uint16_t altitude,gs,tick;uint8_t nose,track;uint32_t hex_flags;char callsign[9];};
static_assert(sizeof(CachedTarget)==28,"Compact target snapshots");
}
void cacheTargets(uint8_t hub,const adsb::Aircraft* planes,size_t count,uint32_t stamp){
 if(!ready || hub>=hubs::kHubCount)return;
 xSemaphoreTake(lock,portMAX_DELAY);
 char path[24];snprintf(path,sizeof(path),"/targets%u.bin",hub);
 auto file=SPIFFS.open(path,FILE_WRITE);
 if(file){
  TargetHeader h{kMagic,session,stamp,static_cast<uint16_t>(count),1};
  file.write(reinterpret_cast<const uint8_t*>(&h),sizeof(h));
  for(size_t i=0;i<count;++i){
   const auto& a=planes[i];const auto f=adsb::makeTrailFix(hub,a.lat,a.lon,a.altitude_ft,stamp-a.pos_age_ms,a.hex);
   CachedTarget c{f.lat_e4,f.lon_e4,f.altitude_ft,static_cast<uint16_t>(std::max(0.0f,a.gs_knots)),f.tick,
    static_cast<uint8_t>(a.nose_deg*256/360),static_cast<uint8_t>(a.track_deg*256/360),
    f.hex|(static_cast<uint32_t>(a.trend)<<24)|(static_cast<uint32_t>(a.altitude_source)<<26)|(a.departure_green?0x10000000u:0)|(a.arrival_blue?0x20000000u:0)|(a.is_other_airline?0x40000000u:0),{}};
   std::strncpy(c.callsign,a.callsign,sizeof(c.callsign)-1);
   file.write(reinterpret_cast<const uint8_t*>(&c),sizeof(c));
  }
  file.close();
 }
 xSemaphoreGive(lock);
}
size_t loadTargets(uint8_t hub,adsb::Aircraft* planes,size_t max_count,uint32_t* stamp){
 if(!ready || hub>=hubs::kHubCount)return 0;
 xSemaphoreTake(lock,portMAX_DELAY);
 char path[24];snprintf(path,sizeof(path),"/targets%u.bin",hub);
 auto file=SPIFFS.open(path,FILE_READ);TargetHeader h{};size_t n=0;
 if(file && file.read(reinterpret_cast<uint8_t*>(&h),sizeof(h))==sizeof(h)
    && h.reserved==1 && h.magic==kMagic && h.session==session && millis()-h.stamp<=120000 && h.count<=adsb::kMaxAircraft){
  CachedTarget c{};
  while(n<h.count && n<max_count && file.read(reinterpret_cast<uint8_t*>(&c),sizeof(c))==sizeof(c)){
   auto& a=planes[n++];a=adsb::Aircraft{};
   a.lat=hubs::kHubs[hub].lat+c.lat*.0001f;a.lon=hubs::kHubs[hub].lon+c.lon*.0001f;
   a.altitude_ft=c.altitude;a.gs_knots=c.gs;a.nose_deg=c.nose*360.0f/256;a.track_deg=c.track*360.0f/256;
   a.pos_age_ms=adsb::fixAgeMs(c.tick,h.stamp);a.trend=static_cast<adsb::AltitudeTrend>((c.hex_flags>>24)&3);
   a.altitude_source=(c.hex_flags>>26)&3;
   a.departure_green=(c.hex_flags&0x10000000u)!=0;
   a.arrival_blue=(c.hex_flags&0x20000000u)!=0;
   a.is_other_airline=(c.hex_flags&0x40000000u)!=0;
   std::strncpy(a.callsign,c.callsign,sizeof(a.callsign)-1);
   snprintf(a.hex,sizeof(a.hex),"%06lx",static_cast<unsigned long>(c.hex_flags&0xffffff));
  }
  *stamp=h.stamp;
 }
 file.close();xSemaphoreGive(lock);return n;
}

}
