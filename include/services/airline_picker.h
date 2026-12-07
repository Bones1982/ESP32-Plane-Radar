// Implements button-driven airline selection without a running web portal.
#pragma once
#include "services/tap_gesture.h"
#include "services/airline_focus.h"
namespace services {
enum class PickerResult {None,Redraw,Save,Cancel};
class AirlinePicker {
 bool active_=false;unsigned candidate_=0;
 public:
 bool active()const{return active_;}
 unsigned candidate()const{return candidate_;}
 void close(){active_=false;}
 PickerResult update(TapAction action,unsigned current){
  if(!active_){
   if(action!=TapAction::Triple)return PickerResult::None;
   active_=true;candidate_=current<6?current:0;return PickerResult::Redraw;
  }
  if(action==TapAction::Single){candidate_=(candidate_+1)%6;return PickerResult::Redraw;}
  if(action==TapAction::Double)return PickerResult::Save;
  if(action==TapAction::Triple){close();return PickerResult::Cancel;}
  return PickerResult::None;
 }
};
}
