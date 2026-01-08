#pragma once

#include <asio.hpp>
#include <memory>
#include <set>
#include "Session.h"

// Forward declaration
namespace lm::game {
    class ZoneManager;
}

namespace lm::net {

/// TCP 서버 클래스
/// ASIO 기반 비동기 서버
class TcpServer {
public:
    TcpServer(asio::io_context& ioContext, uint16_t port);
    ~TcpServer();
    
    /// 서버 시작
    void Start();
    
    /// 서버 중지
    void Stop();
    
    /// ZoneManager 설정
    void SetZoneManager(lm::game::ZoneManager* zoneManager) {
        _zoneManager = zoneManager;
    }
    
    /// 실행 중 여부
    bool IsRunning() const { return _isRunning; }
    
    /// 연결된 세션 수
    size_t GetSessionCount() const { return _sessions.size(); }
    
private:
    /// 연결 수락
    void DoAccept();
    
    /// 세션 제거
    void RemoveSession(std::shared_ptr<Session> session);
    
    asio::io_context& _ioContext;
    asio::ip::tcp::acceptor _acceptor;
    bool _isRunning;
    
    std::set<std::shared_ptr<Session>> _sessions;
    lm::game::ZoneManager* _zoneManager;
};

} // namespace lm::net
