// Controls the initial instruction screen while radar data begins collecting.
#pragma once
#include <cstdint>
namespace services {
class StartupLegend {
 bool active_=false;uint32_t started_=0;
 public:
 void start(uint32_t now){started_=now;active_=true;}
 bool active()const{return active_;}
 bool dismiss(uint32_t now,bool tap){
  if(!active_ || (!tap && now-started_<30000))return false;
  active_=false;return true;
 }
};
}
