#pragma once
#include <cstdint>
namespace services::weather {
/** Refresh all seven local QNHs at most every 30 min; retry failures after 60s. */
void refresh();
/** Uses standard 1013.25 hPa if no reasonably recent METAR is available. */
float qnh(uint8_t hub);
bool hasRecentPressure(uint8_t hub);
}
