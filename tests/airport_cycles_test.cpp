#include <cassert>
#include <cstring>
#include <cmath>
#include "services/united_hubs.h"
#include "services/agl.h"
#include "data/hub_water.h"
int main(){
 const char* codes[]={"UA","DL","AA","WN","B6","AS"};
 const char* expected[][10]={
 {"ORD","IAD","EWR","SFO","LAX","DEN","IAH"},
 {"ATL","DTW","LGA","JFK","BOS","SEA","LAX","SLC","MSP"},
 {"DFW","ORD","CLT","MIA","DCA","PHL","LGA","JFK","LAX","PHX"},
 {"DAL","MDW","BNA","BWI","LAS","PHX","DEN","HOU"},
 {"JFK","BOS","SJU","LAX","MCO","FLL"},
 {"SEA","LAX","SAN","HNL","ANC","PDX","SFO"}};
 for(unsigned a=0;a<6;++a){
  assert(services::focus::select(codes[a]));auto hub=services::hubs::first();
  for(unsigned i=0;i<services::hubs::kCycleSizes[a];++i){
   assert(!std::strcmp(services::hubs::kHubs[hub].code,expected[a][i]));
   hub=services::hubs::next(hub);
  }
  assert(hub==services::hubs::first());
 }
 assert(services::hubs::kHubCount==34);
 assert(sizeof(data::hub_water::kMaps)/sizeof(data::hub_water::kMaps[0])==services::hubs::kHubCount);
 for(unsigned h=0;h<services::hubs::kHubCount;++h){
  const auto& airport=services::hubs::kHubs[h];
  const float feet=services::agl::terrainFeet(h,airport.lat,airport.lon);
  assert(std::isfinite(feet)&&feet>=0&&feet<20000);
  assert(std::isnan(services::agl::terrainFeet(h,airport.lat+10,airport.lon)));
  const auto& map=data::hub_water::kMaps[h];
  assert(map.offset+map.count<=sizeof(data::hub_water::kSpans)/sizeof(data::hub_water::kSpans[0]));
  const char* id=services::hubs::icao(h);assert(std::strlen(id)==4);
  if(!std::strcmp(airport.code,"ANC"))assert(!std::strcmp(id,"PANC"));
  if(!std::strcmp(airport.code,"HNL"))assert(!std::strcmp(id,"PHNL"));
  if(!std::strcmp(airport.code,"SJU"))assert(!std::strcmp(id,"TJSJ"));
 }
}
