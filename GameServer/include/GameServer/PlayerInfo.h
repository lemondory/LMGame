#pragma once

#include <cstdint>
#include <memory>
#include "GameServer/ZoneTypes.h"

namespace lm::game {

/// 플레이어 정보 (간단한 버전)
struct PlayerInfo {
    uint64_t sessionId;
    ZoneId currentZone;
    std::string name;
    
    PlayerInfo() 
        : sessionId(0)
        , currentZone(ZONE_INVALID)
        , name("") {}
};

} // namespace lm::game
