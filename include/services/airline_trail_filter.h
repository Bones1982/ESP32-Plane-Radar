// Recognizes the aircraft categories eligible for other-airliner statistics.
#pragma once
#include "services/aircraft_filter.h"
namespace services::adsb {
// Only the selected mainline airline contributes recorded trails.
inline bool showAirlineTrail(const char* flight,const char*,bool ground,bool has_altitude,
                            float feet,int minimum=1000,int maximum=30000){
 return showUnitedMainline(flight,ground,has_altitude,feet,minimum,maximum);
}
// ICAO equipment allowlist, not a broad manufacturer prefix: excludes business
// jets (including Airbus/Boeing corporate variants) and small GA models.
inline bool airlinerType(const char* type){
 if(!type)return false;
 const char* types[]={"A318","A319","A320","A321","A20N","A21N","A19N",
 "A306","A30B","A310","A332","A333","A338","A339","A342","A343","A345","A346","A359","A35K","A388","BCS1","BCS3",
 "B712","B721","B722","B731","B732","B733","B734","B735","B736","B737","B738","B739","B37M","B38M","B39M","B3XM",
 "B741","B742","B743","B744","B748","B74S","B752","B753","B762","B763","B764","B772","B773","B77L","B77W","B778","B779","B788","B789","B78X",
 "E135","E145","E170","E175","E190","E195","E290","E295","CRJ1","CRJ2","CRJ7","CRJ9","CRJX",
 "AT43","AT45","AT46","AT72","AT73","AT75","AT76","DH8A","DH8B","DH8C","DH8D","D328","J328","SF34","SB20",
 "B462","B463","RJ70","RJ85","RJ1H","F70","F100","F50","MD81","MD82","MD83","MD87","MD88","MD90","DC93","DC94","DC95","DC10","MD11","SU95","A148","A158","C919","AJ27"};
 for(auto t:types)if(std::strcmp(type,t)==0)return true;
 return false;
}
inline bool countAirliner(const char* type,bool ground,bool has_altitude,float feet,
                          int minimum=1000,int maximum=30000){
 return !ground && has_altitude && std::isfinite(feet) && feet>=minimum && feet<=maximum && airlinerType(type);
}
}
