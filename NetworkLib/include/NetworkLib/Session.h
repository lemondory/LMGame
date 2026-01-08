#pragma once

#include <asio.hpp>
#include <memory>
#include <array>
#include "Common/Packet.h"
#include "Common/Logger.h"

namespace lm::net {

/// 클라이언트 세션 클래스
/// 각 클라이언트 연결을 관리
class Session : public std::enable_shared_from_this<Session> {
public:
    explicit Session(asio::ip::tcp::socket socket);
    ~Session();
    
    /// 세션 시작 (비동기 읽기 시작)
    void Start();
    
    /// 패킷 전송
    void SendPacket(const lm::common::Packet& packet);
    
    /// 세션 ID 가져오기
    uint64_t GetSessionId() const { return _sessionId; }
    
    /// 연결 여부 확인
    bool IsConnected() const { return _socket.is_open(); }
    
private:
    /// 비동기 읽기
    void DoRead();
    
    /// 비동기 쓰기
    void DoWrite();
    
    /// 패킷 처리
    void ProcessPacket(const lm::common::Packet& packet);
    
    asio::ip::tcp::socket _socket;
    uint64_t _sessionId;
    
    // 수신 버퍼
    std::array<uint8_t, 8192> _readBuffer;
    std::vector<uint8_t> _incompleteData;  // 불완전한 패킷 데이터
    
    // 송신 버퍼
    std::vector<lm::common::Packet> _writeQueue;
    bool _isWriting;
    
    static uint64_t s_nextSessionId;
};

} // namespace lm::net
