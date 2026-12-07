// Selects directional marker and label styling for focus and other-airline aircraft.
#pragma once
#include <cstdio>
#include <cstring>
#include <cstddef>
#include "services/airline_focus.h"
namespace ui {
inline bool showUnitedFlightLabels(size_t visible_targets){return visible_targets<=10;}
inline bool formatUnitedFlightLabel(const char* callsign,char* out,size_t length){
 if(!out || !length)return false;out[0]=0;
 if(!services::focus::matches(callsign))return false;
 while(*callsign==' ')++callsign;
 std::snprintf(out,length,"%s%s",services::focus::current().code,callsign+3);return true;
}
}
