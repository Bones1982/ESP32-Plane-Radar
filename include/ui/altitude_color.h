#pragma once
#include <cstdint>
namespace ui::trails {
struct Rgb { uint8_t r,g,b; };
// Reported altitude in feet: below 3,000 red, 10,000 yellow, 20,000 and above green.
inline Rgb altitudeColor(float feet) {
  if(feet<3000) return {255,0,0};
  if(feet<10000) return {255,static_cast<uint8_t>((feet-3000)*255/7000),0};
  if(feet<20000) return {static_cast<uint8_t>((20000-feet)*255/10000),255,0};
  return {0,255,0};
}
}
