// Clips trail geometry safely to the visible radar area.
#pragma once
#include <cmath>
#include <algorithm>
namespace ui::trails {
inline bool clipSegment(int& ax,int& ay,int& bx,int& by,int cx=120,int cy=120,int radius=107){
 const float x=ax-cx,y=ay-cy,dx=bx-ax,dy=by-ay;
 const float a=dx*dx+dy*dy;
 if(a==0)return false;
 const float b=2*(x*dx+y*dy),c=x*x+y*y-radius*radius,disc=b*b-4*a*c;
 if(disc<0)return false;
 const float root=std::sqrt(disc),lo=std::max(0.0f,(-b-root)/(2*a)),hi=std::min(1.0f,(-b+root)/(2*a));
 if(lo>=hi)return false;
 bx=cx+std::lround(x+hi*dx);by=cy+std::lround(y+hi*dy);
 ax=cx+std::lround(x+lo*dx);ay=cy+std::lround(y+lo*dy);
 return ax!=bx || ay!=by;
}
}
