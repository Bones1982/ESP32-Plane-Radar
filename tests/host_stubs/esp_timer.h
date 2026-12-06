#pragma once
#include <cstdint>
extern uint64_t test_ms;
inline int64_t esp_timer_get_time(){return test_ms*1000;}
