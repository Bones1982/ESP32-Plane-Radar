#include "services/trail_store.h"
#include "services/united_hubs.h"
#include <cassert>
#include <cstdio>
#include <cstring>
#include <cmath>
#include <filesystem>
uint64_t test_ms=1000;
int main(){
 using namespace services;
 std::filesystem::remove_all("work/trail-store-native-fixtures");
 trail_store::begin();
 // Thirty-five minutes of reports for every hub, independent of visible hub.
 for(unsigned minute=0;minute<=35;++minute){
  test_ms=1000+minute*60000;
  for(unsigned hub=0;hub<hubs::kHubCount;++hub){
   adsb::Aircraft a{};a.lat=hubs::kHubs[hub].lat+minute*.0001f;a.lon=hubs::kHubs[hub].lon;
   a.is_other_airline=hub!=0;std::snprintf(a.callsign,9,hub?"DAL%u":"UAL%u",hub+1);
   a.altitude_ft=10000+hub*100;a.pos_age_ms=0;std::snprintf(a.hex,7,"%06x",hub+1);
   auto fix=adsb::makeTrailFix(hub,a.lat,a.lon,a.altitude_ft,test_ms,a.hex,hub==0);
   trail_store::append(hub,&fix,1,test_ms);
   trail_store::cacheTargets(hub,&a,1,test_ms);
  }
 }
 for(unsigned hub=0;hub<hubs::kHubCount;++hub){
  static ui::trails::History h;
  h.setCenter(hubs::kHubs[hub].lat,hubs::kHubs[hub].lon);
  trail_store::restore(hub,h);
  char hex[7];std::snprintf(hex,7,"%06x",hub+1);
  const auto* t=h.find(hex);assert(t && t->count>=30);
  assert(bool(t->direction&1)==(hub==0));
  assert(ui::trails::altitudeFeet(h.pointAt(*t,t->count-1))==10000+hub*100);
  assert(ui::trails::ageMs(h.pointAt(*t,0),test_ms)<=ui::trails::kLifetimeMs+1024);
  assert(std::fabs(h.latitude(h.pointAt(*t,t->count-1))-(hubs::kHubs[hub].lat+.0035f))<.00015);
  if(hub)assert(!h.find("000001"));
  adsb::Aircraft targets[2];uint32_t stamp=0;
  assert(trail_store::loadTargets(hub,targets,2,&stamp)==1);
  assert(stamp==test_ms && std::strcmp(targets[0].hex,hex)==0);
  assert(targets[0].altitude_ft==10000+hub*100);
  assert(targets[0].is_other_airline==(hub!=0));
  char call[9];std::snprintf(call,9,hub?"DAL%u":"UAL%u",hub+1);assert(std::strcmp(targets[0].callsign,call)==0);
  assert(std::fabs(targets[0].lat-hubs::kHubs[hub].lat-.0035f)<.00015);
 }
 test_ms+=31*60000;
 static ui::trails::History expired;expired.setCenter(hubs::kHubs[0].lat,hubs::kHubs[0].lon);
 trail_store::restore(0,expired);assert(!expired.find("000001"));
 adsb::Aircraft stale[1];uint32_t stamp=0;assert(trail_store::loadTargets(0,stale,1,&stamp)==0);
 // A reboot/session change must never revive records with old millis timestamps.
 trail_store::begin();
 static ui::trails::History reboot;reboot.setCenter(hubs::kHubs[0].lat,hubs::kHubs[0].lon);
 trail_store::restore(0,reboot);assert(!reboot.find("000001"));
}
