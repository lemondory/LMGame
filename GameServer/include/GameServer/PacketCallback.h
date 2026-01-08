#pragma once

#include <functional>
#include "Common/Packet.h"

namespace lm::game {

/// 패킷 응답 콜백 타입
/// Zone에서 처리한 패킷을 다시 Session으로 보내기 위한 콜백
using PacketResponseCallback = std::function<void(uint64_t sessionId, const lm::common::Packet& packet)>;

} // namespace lm::game
