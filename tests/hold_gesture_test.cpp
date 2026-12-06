#include "services/hold_gesture.h"
#include <cassert>
int main(){using namespace services;HoldGesture g;
 assert(g.update(true,2999)==HoldAction::None);
 assert(g.update(true,3000)==HoldAction::Key);
 assert(g.update(true,9000)==HoldAction::None);
 assert(g.update(true,10000)==HoldAction::ResetWifi);
 assert(g.update(true,11000)==HoldAction::None);
 g.update(false,0);assert(g.update(true,3000)==HoldAction::Key);
 g.update(false,0);assert(g.update(true,10000)==HoldAction::ResetWifi);
 assert(g.update(true,10001)==HoldAction::None);
}