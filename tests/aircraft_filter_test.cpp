#include <initializer_list>

#include "services/aircraft_filter.h"
#include <cassert>
#include <limits>
int main() {
  using services::adsb::showUnitedMainline;
  assert(showUnitedMainline("UAL123  ",false,true,1000,1000));
  assert(showUnitedMainline("UAL99",false,true,29999,1000,30000));
  assert(showUnitedMainline("UAL99",false,true,30000,1000,30000));
  assert(!showUnitedMainline("UAL99",false,true,30001,1000,30000));
  assert(!showUnitedMainline("UAL99",false,true,35000,1000));
  assert(!showUnitedMainline("UAL99",false,true,std::numeric_limits<float>::infinity(),1000,30000));
  assert(!showUnitedMainline("UAL123",true,true,5000,1000));
  assert(!showUnitedMainline("UAL123",false,true,999,1000));
  assert(!showUnitedMainline("UAL123",false,false,5000,1000));
  assert(!showUnitedMainline("UAL123",false,true,std::numeric_limits<float>::quiet_NaN(),1000));
  for (auto flight : {"AAL123","SKW123","RPA123","GJS123","UCA123","ASH123","UA123","UAL","UALABC","", "N123UA"})
    assert(!showUnitedMainline(flight,false,true,5000,1000));
}
