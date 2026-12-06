#include <cassert>
#include "services/airline_picker.h"
int main(){
 using namespace services;AirlinePicker p;
 assert(p.update(TapAction::Single,1)==PickerResult::None&&!p.active());
 assert(p.update(TapAction::Double,1)==PickerResult::None);
 assert(p.update(TapAction::Triple,1)==PickerResult::Redraw&&p.active()&&p.candidate()==1);
 for(unsigned i=0;i<6;++i)p.update(TapAction::Single,1);
 assert(p.candidate()==1);
 assert(p.update(TapAction::Double,1)==PickerResult::Save);
 assert(p.update(TapAction::Triple,1)==PickerResult::Cancel&&!p.active());
 assert(focus::selected==0); // Browsing never changes the running feed.
 p.update(TapAction::Triple,5);p.update(TapAction::Single,5);assert(p.candidate()==0);
 p.close();assert(!p.active());
}
