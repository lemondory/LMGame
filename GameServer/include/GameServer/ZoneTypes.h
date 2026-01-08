#pragma once

#include <cstdint>

namespace lm::game {

/// Zone(맵) ID 타입
using ZoneId = uint32_t;

/// 특수 Zone ID
constexpr ZoneId ZONE_INVALID = 0;
constexpr ZoneId ZONE_LOBBY = 1;

} // namespace lm::game
