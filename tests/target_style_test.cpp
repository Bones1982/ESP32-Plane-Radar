#include "ui/target_style.h"
#include <cassert>
int main(){char out[12];assert(ui::showUnitedFlightLabels(10));assert(!ui::showUnitedFlightLabels(11));
 assert(ui::formatUnitedFlightLabel("UAL123",out,sizeof(out)) && std::strcmp(out,"UA123")==0);
 assert(ui::formatUnitedFlightLabel("UAL1234A",out,sizeof(out)) && std::strcmp(out,"UA1234A")==0);
 assert(!ui::formatUnitedFlightLabel("AAL123",out,sizeof(out)));
 assert(!ui::formatUnitedFlightLabel("UAL",out,sizeof(out)));
}