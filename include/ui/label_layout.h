// Places compact flight labels in free space and rejects overlapping candidates.
#pragma once
#include <cstdint>
#include <algorithm>
namespace ui {
struct LabelRect{int x,y,w,h;constexpr LabelRect(int px=0,int py=0,int pw=0,int ph=0):x(px),y(py),w(pw),h(ph){}};
inline bool overlaps(const LabelRect& a,const LabelRect& b){
 return a.x<b.x+b.w && b.x<a.x+a.w && a.y<b.y+b.h && b.y<a.y+a.h;
}
class LabelLayout {
 LabelRect occupied_[32];unsigned count_=0;
 public:
 void reset(){count_=0;}
 void reserve(LabelRect r){if(count_<32)occupied_[count_++]=r;}
 bool available(const LabelRect& r)const{
  if(r.y<60 || r.y+r.h>200 || r.x<0 || r.x+r.w>240)return false;
  for(int x:{r.x,r.x+r.w})for(int y:{r.y,r.y+r.h})if((x-120)*(x-120)+(y-120)*(y-120)>114*114)return false;
  for(unsigned i=0;i<count_;++i)if(overlaps(r,occupied_[i]))return false;
  return true;
 }
 bool place(int width,int height,int tx,int ty,LabelRect& out,const LabelRect* previous=nullptr){
  if(previous && previous->w==width && previous->h==height && available(*previous)){
   const int dx=previous->x+width/2-tx,dy=previous->y+height/2-ty;
   if(dx*dx+dy*dy<=60*60){out=*previous;reserve(out);return true;}
  }
  int best=0x7fffffff;bool found=false;
  for(int y=60;y+height<=200;y+=3)for(int x=6;x+width<=234;x+=3){
   LabelRect r{x,y,width,height};
   const int dx=std::max(r.x-tx,std::max(0,tx-(r.x+r.w)));
   const int dy=std::max(r.y-ty,std::max(0,ty-(r.y+r.h)));
   const int score=dx*dx+dy*dy;
   if(score>=best || !available(r))continue;
   out=r;best=score;found=true;
  }
  if(found)reserve(out);
  return found; // If no safe space exists, omit this label instead of overlapping.
 }
};
}
