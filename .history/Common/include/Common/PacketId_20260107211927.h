#pragma once

#include <cstdint>

namespace lm::common {

/// 패킷 ID 정의
/// 클라이언트와 서버가 공유하는 패킷 식별자
enum class PacketId : uint16_t {
    // ========== 클라이언트 -> 서버 ==========
    
    // 인증 관련 (1000~1999)
    LOGIN_REQUEST = 1000,
    LOGOUT_REQUEST = 1001,
    HEARTBEAT = 1002,
    
    // 방 관련 (2000~2999)
    JOIN_ROOM_REQUEST = 2000,
    LEAVE_ROOM_REQUEST = 2001,
    ROOM_LIST_REQUEST = 2002,
    CREATE_ROOM_REQUEST = 2003,
    
    // 채팅 (3000~3999)
    CHAT_MESSAGE = 3000,
    
    // 게임 액션 (4000~4999)
    GAME_ACTION = 4000,
    
    // ========== 서버 -> 클라이언트 ==========
    
    // 인증 응답 (5000~5999)
    LOGIN_RESPONSE = 5000,
    LOGOUT_RESPONSE = 5001,
    HEARTBEAT_ACK = 5002,
    
    // 방 응답 (6000~6999)
    JOIN_ROOM_RESPONSE = 6000,
    LEAVE_ROOM_RESPONSE = 6001,
    ROOM_LIST_RESPONSE = 6002,
    CREATE_ROOM_RESPONSE = 6003,
    PLAYER_JOINED = 6004,
    PLAYER_LEFT = 6005,
    
    // 채팅 브로드캐스트 (7000~7999)
    CHAT_BROADCAST = 7000,
    
    // 게임 상태 (8000~8999)
    GAME_STATE_UPDATE = 8000,
    
    // 에러 (9000~9999)
    ERROR_RESPONSE = 9000,
};

/// 에러 코드 정의
enum class ErrorCode : uint16_t {
    UNKNOWN_ERROR = 1000,
    INVALID_CREDENTIALS = 1001,
    SESSION_EXPIRED = 1002,
    INVALID_PACKET = 1003,
    
    ROOM_NOT_FOUND = 2000,
    ROOM_FULL = 2001,
    ALREADY_IN_ROOM = 2002,
    NOT_IN_ROOM = 2003,
    
    PLAYER_NOT_FOUND = 3000,
    INVALID_PLAYER_STATE = 3001,
};

} // namespace lm::common
