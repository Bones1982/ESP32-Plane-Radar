#include "services/other_airline_trends.h"
#include <cassert>
int main(){using namespace services::adsb;OtherAirlineTrends t;
 assert(t.report(1,10000,1000)==AltitudeTrend::Unknown);
 assert(t.report(1,9900,3000)==AltitudeTrend::Unknown);
 assert(t.report(1,9800,5000)==AltitudeTrend::Descending);
 assert(t.report(1,9700,7000)==AltitudeTrend::Descending);
 assert(t.report(1,9800,9000)==AltitudeTrend::Descending);
 assert(t.report(1,9900,11000)==AltitudeTrend::Descending);
 assert(t.report(1,10000,13000)==AltitudeTrend::Climbing);
 assert(t.report(1,9000,140000)==AltitudeTrend::Unknown);
 for(int i=0;i<4;++i)t.report(2,5000+i*100,10000+i*2000);
 assert(t.report(2,5400,18000)==AltitudeTrend::Climbing);
 // Duplicate and older observations cannot fabricate changes.
 assert(t.report(2,100,18000)==AltitudeTrend::Climbing);
 assert(t.report(2,100,17000)==AltitudeTrend::Climbing);
 OtherAirlineCounts c;c.add(AltitudeTrend::Descending);c.add(AltitudeTrend::Climbing);c.add(AltitudeTrend::Unknown);
 assert(c.total()==3 && c.descending==1 && c.climbing==1 && c.unknown==1);
 for(unsigned id=3;id<600;++id)t.report(id,5000,id*2000);
}