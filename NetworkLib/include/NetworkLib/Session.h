#pragma once

#include <asio.hpp>
#include <memory>
#include <array>
#include <functional>
#include <chrono>
#include "Common/Packet.h"
#include "Common/Logger.h"

namespace lm::net {

/// 패킷 라우팅 콜백
using PacketRouter = std::function<void(uint64_t sessionId, const lm::common::Packet& packet)>;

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
    
    /// 패킷 라우팅 콜백 설정
    void SetPacketRouter(PacketRouter router) {
        _packetRouter = router;
    }
    
    /// 세션 ID 가져오기
    uint64_t GetSessionId() const { return _sessionId; }
    
    /// 연결 여부 확인
    bool IsConnected() const { return _socket.is_open(); }
    
private:
    /// Socket 옵션 설정
    void ConfigureSocket();
    
    /// 비동기 읽기
    void DoRead();
    
    /// 비동기 쓰기
    void DoWrite();
    
    /// 패킷 처리
    void ProcessPacket(const lm::common::Packet& packet);
    
    /// 타임아웃 타이머 리셋
    void ResetTimeout();
    
    /// 타임아웃 처리
    void OnTimeout(const std::error_code& ec);
    
    asio::ip::tcp::socket _socket;
    asio::steady_timer _timeoutTimer;
    std::chrono::seconds _timeoutDuration;
    uint64_t _sessionId;
    
    // 수신 버퍼
    std::array<uint8_t, 8192> _readBuffer;
    std::vector<uint8_t> _incompleteData;  // 불완전한 패킷 데이터
    
    // 송신 버퍼
    std::vector<lm::common::Packet> _writeQueue;
    bool _isWriting;
    
    // 패킷 라우팅 콜백
    PacketRouter _packetRouter;
    
    static uint64_t s_nextSessionId;
};

} // namespace lm::net
