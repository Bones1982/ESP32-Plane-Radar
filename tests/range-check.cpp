#include "ui/radar_range.h"
#include <cassert>
#include <cmath>
int main(){
 using namespace ui::radar;
 static_assert(kRangePresetCount==1,"Only 50 NM active; 30 miles commented out");
 static_assert(kDefaultRangeIndex==0,"Default is the only active view");
 assert(std::fabs(kRangePresets[0].outer_km/1.852f-50)<.001f);
 assert(labelDistanceKm(kRangePresets[0])==kRangePresets[0].outer_km);
 assert(!showTagsForRange(kRangePresets[0]));
 assert(airportLabelHeightForRange(kRangePresets[0])==8);
}
