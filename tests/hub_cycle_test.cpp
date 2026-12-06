#include "services/united_hubs.h"
#include <cassert>
#include <cstring>
int main(){
 using namespace services::hubs;
 static_assert(kHubCount==34,"All public airport centers");
 const char* expected[]={"ORD","IAD","EWR","SFO","LAX","DEN","IAH"};
 unsigned index=0;
 for(unsigned i=0;i<7;++i){
  assert(std::strcmp(kHubs[index].code,expected[i])==0);
  assert(kHubs[index].lat>24 && kHubs[index].lat<50);
  assert(kHubs[index].lon > -125 && kHubs[index].lon < -65);
  index=next(index);
 }
 assert(index==0);
 assert(kHubs[1].lon>kHubs[0].lon); // IAD east of ORD
 assert(kHubs[3].lon<kHubs[0].lon); // SFO west of ORD
}
