#include "services/departure_history.h"
#include <cassert>
int main(){using services::adsb::DepartureHistory;DepartureHistory h;bool blue=false;
 assert(!h.report(1,true,0,680,1000,&blue) && !blue);
 assert(!h.report(1,false,5000,9000,2000,&blue)); // ground didn't establish low
 assert(!h.report(1,false,2999,4000,3000,&blue));
 assert(!h.report(1,false,7000,8000,4000,&blue)); // above8k strictly
 assert(h.report(1,false,7100,8001,5000,&blue));
 assert(h.report(1,false,7100,8001,6000,&blue)); // level still gold
 assert(!h.report(1,false,6500,7900,7000,&blue));
 h.report(1,true,0,680,8000,&blue);
 assert(!h.report(1,false,7100,8001,9000,&blue)); // ground reset
 assert(!h.report(2,false,3000,4000,10000,&blue));
 assert(!h.report(2,false,7100,8001,11000,&blue)); // below3k strictly
 h.report(3,false,2999,4000,12000,&blue);
 assert(!h.report(3,false,7100,8001,2713001,&blue)); // missing45min reset
 h.report(4,false,7000,8001,20000,&blue);assert(!blue);
 h.report(4,false,3000,4000,21000,&blue);assert(!blue);
 h.report(4,false,2999,3999,22000,&blue);assert(blue);
 h.report(4,false,2900,3900,23000,&blue);assert(blue); // level keeps blue
 h.report(4,false,3001,4001,24000,&blue);assert(!blue);
 h.report(5,false,7000,8000,25000,&blue);
 h.report(5,false,2800,3800,26000,&blue);assert(!blue); // start must exceed8k
 h.report(6,false,5000,6000,27000,&blue);
 h.report(6,false,9000,10000,28000,&blue);
 h.report(6,false,2500,3500,29000,&blue);assert(!blue); // laterhighnotstart
 h.report(4,true,0,680,30000,&blue);assert(!blue);
 h.report(4,false,2500,3500,31000,&blue);assert(!blue);
 h.report(7,false,9000,10000,32000,&blue);
 h.report(7,false,2500,3500,2733001,&blue);assert(!blue); // Override ages expire even when fresh level reports keep arriving.
 DepartureHistory w;const uint32_t start=1000,limit=DepartureHistory::kWindowMs;
 w.report(20,false,9000,10000,start,&blue);
 w.report(20,false,4000,5000,start+limit-1,&blue);
 w.report(20,false,2500,3500,start+limit,&blue);assert(blue);
 w.report(20,false,2500,3500,start+limit+1,&blue);assert(!blue);
 w.report(21,false,2500,3500,start,&blue);
 w.report(21,false,6000,7000,start+limit-1,&blue);
 assert(w.report(21,false,7100,8100,start+limit,&blue));
 assert(!w.report(21,false,7100,8100,start+limit+1,&blue));
}