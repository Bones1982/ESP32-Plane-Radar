// Defines supported airline identities and saved focus selection.
#pragma once
#include <cstring>
#include <cctype>
namespace services::focus {
struct Airline { const char* code; const char* icao; const char* name; };
inline constexpr Airline kAirlines[]={
 {"UA","UAL","United"},{"DL","DAL","Delta"},{"AA","AAL","American"},
 {"WN","SWA","Southwest"},{"B6","JBU","JetBlue"},{"AS","ASA","Alaska"}};
inline unsigned selected=0;
inline const Airline& current(){return kAirlines[selected<6?selected:0];}
inline bool select(const char* code){
 if(!code)return false;
 for(unsigned i=0;i<6;++i)if(std::strcmp(code,kAirlines[i].code)==0){selected=i;return true;}
 return false;
}
inline bool matches(const char* flight){
 if(!flight)return false;while(*flight==' ')++flight;
 return std::strlen(flight)>=4 && std::strncmp(flight,current().icao,3)==0 &&
        std::isdigit(static_cast<unsigned char>(flight[3]));
}
}
