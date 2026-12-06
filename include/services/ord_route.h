#pragma once
#include <cstring>
#include <cstdint>
namespace services::routes {
enum class Direction : uint8_t { Unknown, Other, Arrival, Departure };
inline bool isOrd(const char* code) {
  return code && (std::strcmp(code,"KORD")==0 || std::strcmp(code,"ORD")==0);
}
inline Direction classify(const char* origin, const char* destination,
                          bool multi_leg = false) {
  if (!origin || !destination || !*origin || !*destination || multi_leg)
    return Direction::Unknown;
  const bool from = isOrd(origin), to = isOrd(destination);
  if (from && to) return Direction::Unknown;
  if (to) return Direction::Arrival;
  if (from) return Direction::Departure;
  return Direction::Other;
}
inline Direction classifyChain(const char* const* airports, size_t count,
                               bool plausible) {
  if (!plausible || count < 2) return Direction::Unknown;
  bool includesOrd = false;
  for (size_t i=0; i<count; ++i) {
    if (!airports[i] || !*airports[i]) return Direction::Unknown;
    includesOrd = includesOrd || isOrd(airports[i]);
  }
  if (!includesOrd) return Direction::Other;
  // A chain involving ORD does not identify the current active leg.
  return count == 2 ? classify(airports[0], airports[1]) : Direction::Unknown;
}
inline bool visible(Direction direction) {
  return direction != Direction::Other;
}
} // namespace services::routes
