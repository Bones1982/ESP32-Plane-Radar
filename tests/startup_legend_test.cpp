#include "services/startup_legend.h"
#include <cassert>
int main(){services::StartupLegend s;assert(!s.active());s.start(1000);
 assert(s.active() && !s.dismiss(30999,false));assert(s.dismiss(31000,false));assert(!s.active());
 assert(!s.dismiss(31001,true));s.start(40000);assert(s.dismiss(40001,true));
 s.start(0xfffff000);assert(!s.dismiss(0xfffff001,false));assert(s.dismiss(uint32_t(0xfffff000u+30000u),false));
}