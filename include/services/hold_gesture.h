// Separates the key-display hold from the longer Wi-Fi reset hold.
#pragma once
#include <cstdint>
namespace services {
enum class HoldAction {None,Key,ResetWifi};
class HoldGesture {
 bool key_=false,reset_=false;
 public:
 HoldAction update(bool down,uint32_t held,uint32_t key_ms=3000,uint32_t reset_ms=10000){
  if(!down){key_=reset_=false;return HoldAction::None;}
  if(held>=reset_ms && !reset_){reset_=true;return HoldAction::ResetWifi;}
  if(held>=key_ms && !key_ && !reset_){key_=true;return HoldAction::Key;}
  return HoldAction::None;
 }
};
}
