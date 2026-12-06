#include "ui/label_layout.h"
#include <cassert>
int main(){ui::LabelLayout layout;ui::LabelRect placed[10];
 for(int i=0;i<10;++i)layout.reserve({110+i%3*5,95+i/3*5,10,10});
 layout.reserve({102,106,36,25});
 for(int i=0;i<10;++i){assert(layout.place(46,12,120,110,placed[i]));
  for(int j=0;j<i;++j)assert(!ui::overlaps(placed[i],placed[j]));
  assert(placed[i].y>=60 && placed[i].y+placed[i].h<=200);
  for(int x:{placed[i].x,placed[i].x+placed[i].w})for(int y:{placed[i].y,placed[i].y+placed[i].h})assert((x-120)*(x-120)+(y-120)*(y-120)<=114*114);
 }
 ui::LabelLayout stable;ui::LabelRect p;assert(stable.place(46,12,120,110,p,&placed[0]));
 assert(p.x==placed[0].x && p.y==placed[0].y);
 ui::LabelLayout full;full.reserve({0,0,240,240});assert(!full.place(46,12,120,110,p));
}