// Groups debounced button taps into single, double and triple-click actions.
#pragma once
#include <cstdint>
namespace services {
enum class TapAction { None, Single, Double, Triple };
class TapGesture {
 public:
  TapAction update(uint32_t now,bool tap) {
    if(tap) {
      if(count_ && static_cast<uint32_t>(now-at_)>350) {
        const auto previous=action();count_=1;at_=now;return previous;
      }
      ++count_;at_=now;
      if(count_==3) {count_=0;return TapAction::Triple;}
    } else if(count_ && static_cast<uint32_t>(now-at_)>=350) {
      const auto result=action();count_=0;return result;
    }
    return TapAction::None;
  }
 private:
  TapAction action() const {return count_==2 ? TapAction::Double : TapAction::Single;}
  uint8_t count_=0;
  uint32_t at_=0;
};
}
