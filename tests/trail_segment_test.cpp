#include "ui/trail_segment.h"
#include <cassert>
int main(){
 int ax=120,ay=120,bx=130,by=130;assert(ui::trails::clipSegment(ax,ay,bx,by));assert(bx==130);
 ax=-100;ay=120;bx=400;by=120;assert(ui::trails::clipSegment(ax,ay,bx,by));assert(ax==13 && bx==227);
 ax=0;ay=0;bx=20;by=20;assert(!ui::trails::clipSegment(ax,ay,bx,by));
 ax=120;ay=120;bx=120;by=120;assert(!ui::trails::clipSegment(ax,ay,bx,by));
}
