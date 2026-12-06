#include "services/ord_route.h"
#include <cassert>
int main() {
 using namespace services::routes;
 assert(classify("KLAX","KORD")==Direction::Arrival);
 assert(classify("KORD","KSFO")==Direction::Departure);
 assert(classify("EGLL","KIAD")==Direction::Other);
 assert(classify("KORD","KORD")==Direction::Unknown);
 assert(classify("", "KORD")==Direction::Unknown);
 assert(classify(nullptr,"KORD")==Direction::Unknown);
 assert(classify("KLAX","KORD",true)==Direction::Unknown);
 const char* nonOrd[]={"KSLC","KDEN","KAUS"};
 const char* viaOrd[]={"KROC","KORD","KOMA"};
 const char* arriving[]={"KMSP","KORD"};
 const char* departing[]={"KORD","KMCI"};
 assert(classifyChain(nonOrd,3,true)==Direction::Other);
 assert(classifyChain(viaOrd,3,true)==Direction::Unknown);
 assert(classifyChain(arriving,2,true)==Direction::Arrival);
 assert(classifyChain(departing,2,true)==Direction::Departure);
 assert(classifyChain(arriving,2,false)==Direction::Unknown);
 assert(visible(Direction::Arrival)); assert(visible(Direction::Departure));
 assert(visible(Direction::Unknown)); assert(!visible(Direction::Other));
}
