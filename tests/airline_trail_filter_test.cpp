#include "services/airline_trail_filter.h"
#include <cassert>
#include <initializer_list>
int main(){using namespace services::adsb;
 assert(showAirlineTrail("UAL123","B738",false,true,5000));
 for(auto call:{"AAL123","DAL123","SKW123","N12345"})assert(!showAirlineTrail(call,"B738",false,true,5000));
 for(auto type:{"B738","A320","BCS3","CRJ9","E175","AT76","DH8D"})assert(countAirliner(type,false,true,5000));
 for(auto type:{"C172","C208","C700","GLF6","E55P","PC12","BE20","ACJ","B77J","","B999"})assert(!countAirliner(type,false,true,5000));
 assert(!countAirliner("A320",true,true,5000));
 assert(!countAirliner("A320",false,false,5000));
 assert(!countAirliner("A320",false,true,999));
 assert(!countAirliner("A320",false,true,30001));
 assert(countAirliner("A320",false,true,30000));
}