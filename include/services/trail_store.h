// Caches bounded aircraft history per airport during the current powered session.
#pragma once
#include <cstddef>
#include <cstdint>
#include "services/adsb_client.h"
#include "ui/trail_history.h"
namespace services::trail_store {
void begin();
void append(uint8_t hub,const adsb::TrailFix* planes,size_t count,uint32_t report_ms);
void restore(uint8_t hub,ui::trails::History& history);
void cacheTargets(uint8_t hub,const adsb::Aircraft* planes,size_t count,uint32_t stamp);
size_t loadTargets(uint8_t hub,adsb::Aircraft* planes,size_t max_count,uint32_t* stamp);
}
