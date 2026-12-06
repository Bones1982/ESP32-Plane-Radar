#include "ui/altitude_color.h"
#include <cassert>
#include <initializer_list>
int main(){
 using ui::trails::altitudeColor;
 for(float h:{0.f,1000.f,2999.f,3000.f}){const auto c=altitudeColor(h);assert(c.r==255 && c.g==0 && c.b==0);}
 const auto m=altitudeColor(10000);assert(m.r==255 && m.g==255 && m.b==0);
 for(float h:{20000.f,45000.f}){const auto c=altitudeColor(h);assert(c.r==0 && c.g==255 && c.b==0);}
 const auto l=altitudeColor(6500);assert(l.r==255 && l.g>100 && l.g<150);
 const auto u=altitudeColor(15000);assert(u.g==255 && u.r>100 && u.r<150);
}
