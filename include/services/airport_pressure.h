// Retrieves airport QNH for altitude correction; no weather UI or route lookup is provided.
#pragma once
#include <cstdint>
namespace services::pressure {
/** Refresh configured airport QNHs at most every 30 min; retry failures after 60s. */
void refresh();
/** Uses standard 1013.25 hPa if no reasonably recent METAR is available. */
float qnh(uint8_t hub);
bool hasRecentPressure(uint8_t hub);
}
