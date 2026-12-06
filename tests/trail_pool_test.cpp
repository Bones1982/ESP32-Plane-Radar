#include "ui/trail_history.h"
#include <cassert>
#include <cstdio>
int main(){
 static ui::trails::History h;h.setCenter(42,-88);
 for(unsigned round=0;round<70;++round){
  for(unsigned plane=0;plane<256;++plane){
   char hex[7];snprintf(hex,sizeof(hex),"%06x",plane+1);
   const uint32_t now=100000+round*30000;
   h.record(hex,42+plane*.0001f+round*.000001f,-88,now,now,0,5000);
  }
 }
 bool used[ui::trails::kPoolSize]={};unsigned total=0;
 for(unsigned t=0;t<ui::trails::kTrackCount;++t){
  const auto& track=h.tracks()[t];unsigned count=0;
  for(uint16_t n=track.head;n!=ui::trails::kNoPoint;n=h.node(n).next){
   assert(n<ui::trails::kPoolSize && !used[n]);used[n]=true;++count;assert(count<=ui::trails::kPointCount);
  }
  assert(count==track.count);total+=count;
 }
 assert(total<=ui::trails::kPoolSize && total>2000);
}
