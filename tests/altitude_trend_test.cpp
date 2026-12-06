#include "services/altitude_trend.h"
#include "services/other_airline_trends.h"
#include <cassert>
int main(){using namespace services::adsb;
 assert(chooseAltitudeTrend(5,3,AltitudeTrend::Climbing)==AltitudeTrend::Descending);
 assert(chooseAltitudeTrend(3,5,AltitudeTrend::Descending)==AltitudeTrend::Climbing);
 assert(chooseAltitudeTrend(2,2,AltitudeTrend::Descending)==AltitudeTrend::Descending);
 assert(chooseAltitudeTrend(2,2,AltitudeTrend::Climbing)==AltitudeTrend::Climbing);
 assert(chooseAltitudeTrend(0,0,AltitudeTrend::Unknown)==AltitudeTrend::Unknown);
 assert(chooseAltitudeTrend(1,0,AltitudeTrend::Descending)==AltitudeTrend::Unknown);
 AltitudeTrends u;OtherAirlineTrends o;uint32_t now=1000;
 auto feed=[&](float feet,AltitudeTrend expected){assert(u.report("abc123",feet,1,now)==expected);assert(o.report(0xabc123,feet,now)==expected);now+=2000;};
 feed(10000,AltitudeTrend::Unknown);feed(9900,AltitudeTrend::Unknown);feed(9800,AltitudeTrend::Descending);
 // The initial two drops stay in a full 20-reading window.
 for(int i=0;i<17;++i)feed(9800,AltitudeTrend::Descending);
 feed(9800,AltitudeTrend::Unknown); // report21 evicts first drop
 now+=121000;
 feed(10000,AltitudeTrend::Unknown);feed(9900,AltitudeTrend::Unknown);feed(9800,AltitudeTrend::Descending);
 feed(9900,AltitudeTrend::Descending);feed(10000,AltitudeTrend::Climbing); // tie follows last rise
 feed(9900,AltitudeTrend::Descending);feed(9800,AltitudeTrend::Descending);feed(9700,AltitudeTrend::Descending);
 feed(9800,AltitudeTrend::Descending); // 5 down vs3 up
 for(int i=0;i<20;++i){u.report("abc123",9800,1,now);o.report(0xabc123,9800,now);now+=2000;}
 feed(9800,AltitudeTrend::Unknown);
 assert(u.report("abc123",9700,2,now)==AltitudeTrend::Unknown);
}