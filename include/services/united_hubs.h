// Defines airport centers and ordered cycles for all supported airline focuses; indices also identify caches.
#pragma once
#include <cstddef>
#include <cstdint>
#include "services/airline_focus.h"
namespace services::hubs {
struct Hub {const char* code;double lat,lon;};
// Stable global airport IDs; cycles below are airline-specific.
constexpr Hub kHubs[]={
 {"ORD",41.9769403,-87.9081497},
 {"IAD",38.9445000,-77.4558030},
 {"EWR",40.6894000,-74.1705450},
 {"SFO",37.6198060,-122.3748210},
 {"LAX",33.9425010,-118.4079970},
 {"DEN",39.8600270,-104.6737920},
 {"IAH",29.9844000,-95.3414000},
 {"ATL",33.6367000,-84.4281010},
 {"DTW",42.2137700,-83.3537860},
 {"LGA",40.7771990,-73.8725970},
 {"JFK",40.6394470,-73.7793170},
 {"BOS",42.3619700,-71.0079000},
 {"SEA",47.4479430,-122.3102760},
 {"SLC",40.7888600,-111.9798660},
 {"MSP",44.8800810,-93.2217410},
 {"DFW",32.8968010,-97.0380020},
 {"CLT",35.2140007,-80.9431000},
 {"MIA",25.7960110,-80.2897510},
 {"DCA",38.8521000,-77.0376970},
 {"PHL",39.8718990,-75.2410960},
 {"PHX",33.4353020,-112.0059050},
 {"DAL",32.8447760,-96.8476530},
 {"MDW",41.7859990,-87.7524030},
 {"BNA",36.1245000,-86.6782000},
 {"BWI",39.1754000,-76.6682970},
 {"LAS",36.0833610,-115.1518170},
 {"HOU",29.6453360,-95.2768120},
 {"SJU",18.4394000,-66.0018010},
 {"MCO",28.4293995,-81.3089981},
 {"FLL",26.0725990,-80.1527020},
 {"SAN",32.7336010,-117.1900020},
 {"HNL",21.3183870,-157.9256700},
 {"ANC",61.1790040,-149.9925610},
 {"PDX",45.5886990,-122.5980000},
};
constexpr size_t kHubCount=sizeof(kHubs)/sizeof(kHubs[0]);
constexpr uint8_t kCycles[6][10]={
 {0,1,2,3,4,5,6},
 {7,8,9,10,11,12,4,13,14},
 {15,0,16,17,18,19,9,10,4,20},
 {21,22,23,24,25,20,5,26},
 {10,11,27,4,28,29},
 {12,4,30,31,32,33,3},
};
constexpr uint8_t kCycleSizes[]={7,9,10,8,6,7};
inline uint8_t first(){return kCycles[focus::selected][0];}
inline uint8_t next(uint8_t index){
 const auto a=focus::selected;
 for(unsigned i=0;i<kCycleSizes[a];++i)
  if(kCycles[a][i]==index)return kCycles[a][(i+1)%kCycleSizes[a]];
 return first();
}
inline const char* icao(uint8_t index){
 static const char* ids[]={
 "KORD",
 "KIAD",
 "KEWR",
 "KSFO",
 "KLAX",
 "KDEN",
 "KIAH",
 "KATL",
 "KDTW",
 "KLGA",
 "KJFK",
 "KBOS",
 "KSEA",
 "KSLC",
 "KMSP",
 "KDFW",
 "KCLT",
 "KMIA",
 "KDCA",
 "KPHL",
 "KPHX",
 "KDAL",
 "KMDW",
 "KBNA",
 "KBWI",
 "KLAS",
 "KHOU",
 "TJSJ",
 "KMCO",
 "KFLL",
 "KSAN",
 "PHNL",
 "PANC",
 "KPDX",
};
 return index<kHubCount?ids[index]:"";
}
}
