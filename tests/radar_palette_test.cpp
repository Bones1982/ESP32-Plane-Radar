#include "ui/radar_palette.h"
#include <cassert>
#include <cmath>
#include <initializer_list>
using namespace ui::radar;
// Check contrast after the same RGB332 quantization used by the display sprite.
Rgb panel(Rgb c){return {uint8_t((c.r>>5)*255/7),uint8_t((c.g>>5)*255/7),uint8_t((c.b>>6)*255/3)};}
float light(Rgb c){c=panel(c);return .2126f*c.r+.7152f*c.g+.0722f*c.b;}
int main(){
 const auto& d=kDayPalette;const auto& n=kNightPalette;
 assert(light(d.background)-light(d.water)>50);
 assert(light(d.river)>light(d.water));
 assert(light(d.water)-light(d.shore)>25);
 assert(light(d.background)>230);assert(light(n.background)<20);
 for(auto c:{d.label,d.blue,d.gold,d.unknown})assert(light(d.background)-light(c)>80);
 for(auto c:{d.blue,d.gold,d.unknown})assert(light(d.water)-light(c)>60);
 assert(blend565(0x1234,0xabcd,0)==0xabcd);
 assert(blend565(0x1234,0xabcd,1)==0x1234);
 assert(blend565(0xffff,0,0.5f)==uint16_t((15<<11)|(31<<5)|15));
 assert(blend565(0,0xffff,0.25f)>blend565(0,0xffff,0.75f));
 assert(blend565(0x1234,0xabcd,-1)==0xabcd);
 assert(blend565(0x1234,0xabcd,2)==0x1234);
}
