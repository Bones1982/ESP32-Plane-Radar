// Day/night colors are independent of aircraft classification and LCD RGB/BGR wiring.
#pragma once
#include <cstdint>
namespace ui::radar {
struct Rgb { uint8_t r,g,b; };
struct Palette { Rgb background,grid,label,center,runway,water,shore,river,blue,gold,unknown; };
inline constexpr Palette kNightPalette={
 {8,12,16},{40,48,56},{184,196,208},{200,208,216},{96,120,136},
 {12,32,48},{56,80,96},{56,80,96},{0,128,255},{255,192,0},{216,224,232}};
inline constexpr Palette kDayPalette={
 {248,248,240},{180,184,176},{24,32,40},{24,32,40},{88,104,112},
 {128,176,224},{64,112,144},{176,208,224},{0,64,192},{160,96,0},{48,56,64}};
// Blend encoded LCD colors channel-by-channel; swapping RGB/BGR remains consistent.
inline uint16_t blend565(uint16_t foreground,uint16_t background,float strength) {
 if(strength<0)strength=0;if(strength>1)strength=1;
 const auto blend=[&](unsigned shift,unsigned mask){
  return static_cast<uint16_t>(((foreground>>shift)&mask)*strength+
      ((background>>shift)&mask)*(1-strength));
 };
 return (blend(11,31)<<11)|(blend(5,63)<<5)|blend(0,31);
}
}
