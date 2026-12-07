#include "data/hub_water.h"
#include <cassert>
int main(){
 using namespace data::hub_water;
 const unsigned size=sizeof(kSpans)/sizeof(kSpans[0]);
 unsigned kinds[4]={};
 for(const auto& map:kMaps){
  assert(map.offset+map.count<=size);
  for(unsigned i=0;i<map.count;++i){
   const auto& s=kSpans[map.offset+i];
   assert(s.x<240 && s.y<240 && s.length>0 && unsigned(s.x)+s.length<=240);
   assert(s.kind>=1 && s.kind<=3);++kinds[s.kind];
  }
 }
 assert(kinds[1]>0 && kinds[2]>0 && kinds[3]>0);
}
