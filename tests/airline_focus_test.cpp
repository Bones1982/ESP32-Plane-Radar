#include <cassert>
#include <cstring>
#include "services/aircraft_filter.h"
#include "services/airline_trail_filter.h"
#include "ui/target_style.h"
int main(){
 const char* codes[]={"UA","DL","AA","WN","B6","AS"};
 const char* flights[]={"UAL123","DAL123","AAL123","SWA123","JBU123","ASA123"};
 for(int i=0;i<6;++i){
  assert(services::focus::select(codes[i]));
  for(int j=0;j<6;++j){
   assert(services::adsb::showUnitedMainline(flights[j],false,true,5000,1000)==(i==j));
   assert(services::adsb::showAirlineTrail(flights[j],"B738",false,true,5000)==(i==j));
  }
  assert(!services::adsb::showUnitedMainline(flights[i],true,true,5000,1000));
  assert(!services::adsb::showUnitedMainline(flights[i],false,false,5000,1000));
  char label[20];assert(ui::formatUnitedFlightLabel(flights[i],label,sizeof(label)));
  char expected[20];std::snprintf(expected,sizeof(expected),"%s123",codes[i]);assert(!std::strcmp(label,expected));
  assert(!services::focus::matches("N172GA"));assert(!services::focus::matches(nullptr));
  assert(!services::focus::select("XX"));assert(!std::strcmp(services::focus::current().code,codes[i]));
 }
}
