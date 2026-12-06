#pragma once
#include "services/adsb_client.h"
namespace services::routes {
// Called only by the ADS-B fetch task after releasing its JSON document.
// Resolves at most two uncached callsigns per cycle; unknown routes stay visible in blue.
size_t filterOrdRoutes(adsb::Aircraft* aircraft, size_t count);
}
