#include "services/tap_gesture.h"
#include <cassert>
int main(){
 using namespace services;
 TapGesture a;assert(a.update(100,true)==TapAction::None);assert(a.update(449,false)==TapAction::None);assert(a.update(450,false)==TapAction::Single);assert(a.update(451,false)==TapAction::None);
 TapGesture b;assert(b.update(100,true)==TapAction::None);assert(b.update(300,true)==TapAction::None);assert(b.update(649,false)==TapAction::None);assert(b.update(650,false)==TapAction::Double);assert(b.update(800,false)==TapAction::None);
 TapGesture c;assert(c.update(100,true)==TapAction::None);assert(c.update(451,true)==TapAction::Single);assert(c.update(801,false)==TapAction::Single);
 TapGesture d;assert(d.update(0xfffffff0U,true)==TapAction::None);assert(d.update(100,true)==TapAction::None);assert(d.update(450,false)==TapAction::Double);
 TapGesture e;assert(e.update(100,true)==TapAction::None);assert(e.update(300,true)==TapAction::None);assert(e.update(500,true)==TapAction::Triple);assert(e.update(900,false)==TapAction::None);
 TapGesture f;assert(f.update(100,true)==TapAction::None);assert(f.update(300,true)==TapAction::None);assert(f.update(700,true)==TapAction::Double);assert(f.update(1050,false)==TapAction::Single);
}
