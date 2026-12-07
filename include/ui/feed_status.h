// Converts data age into normal, yellow and red freshness warnings.
#pragma once
#include <cstdint>
namespace ui {
enum class FeedStatus {Fresh,Delayed,Stale};
inline FeedStatus feedStatus(uint32_t age_ms){
 return age_ms>60000 ? FeedStatus::Stale : age_ms>=30000 ? FeedStatus::Delayed : FeedStatus::Fresh;
}
}
