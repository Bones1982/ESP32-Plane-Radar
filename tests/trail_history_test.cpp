#include "ui/trail_history.h"
#include <cassert>
#include <cmath>
int main(){
 static ui::trails::History h;
 h.setCenter(41.97694f,-87.90815f);
 const uint32_t start=100000;
 for(unsigned i=0;i<=60;++i)
   h.record("abc123",42+i*.0001f,-88,start+i*30000,start+i*30000,2,1000+i*300);
 const auto* t=h.find("abc123");
 assert(t && t->count==61);
 assert(ui::trails::ageMs(h.pointAt(*t,0),start+1800000)>=1800000);
 assert(ui::trails::ageMs(h.pointAt(*t,0),start+1800000)<1801024);
 assert(std::fabs(h.latitude(h.pointAt(*t,60))-42.006f)<.0001f);
 assert(t->direction==2);
 assert(h.pointAt(*t,0).altitude_ft==1000 && h.pointAt(*t,60).altitude_ft==19000);
 h.record("abc123",42.006f,-88,start+1800000,start+1800000);
 h.record("abc123",42,-88,start+1700000,start+1800000);
 assert(t->count==61); // duplicate and old fixes ignored
 h.record("abc123",42.0061f,-88,start+1830000,start+1830000);
 assert(t->count==61 && t->last_fix==start+1830000);
 h.record("def456",42,-87,start+1830000,start+1830000);
 assert(h.find("def456")->count==1);
 h.record("abc123",43,-86,start+1860000,start+1860000);
 assert(t->count>1 && ui::trails::startsSegment(h.pointAt(*t,t->count-1))); // keep old trail, mark break
 h.record("abc123",43,-86,start+2100000,start+2100000);
 assert(t->count>1 && ui::trails::startsSegment(h.pointAt(*t,t->count-1))); // gap preserves earlier history
 h.record("old123",42,-88,1,200000);
 assert(!h.find("old123"));
 h.record("far123",50,-88,200000,200000);
 assert(!h.find("far123"));
 static ui::trails::History wrap;
 wrap.setCenter(42,-88);
 wrap.record("abc123",42,-88,0xffff9000u,0xffff9000u);
 wrap.record("abc123",42.001f,-88,0x1000u,0x1000u);
 assert(wrap.find("abc123")->count==2);
 assert(ui::trails::ageMs(wrap.pointAt(*wrap.find("abc123"),0),0x1000u)==32768);
 assert(ui::trails::ageMs(wrap.pointAt(*wrap.find("abc123"),0),0x1000u+1800000)>ui::trails::kLifetimeMs);
 wrap.setCenter(41,-88);
 assert(!wrap.find("abc123"));
 assert(sizeof(ui::trails::History)<35000);
}
