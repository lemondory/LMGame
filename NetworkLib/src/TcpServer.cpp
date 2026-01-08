#include "NetworkLib/TcpServer.h"
#include "GameServer/ZoneManager.h"
#include "Common/Logger.h"

using namespace lm::common;

namespace lm::net {

TcpServer::TcpServer(asio::io_context& ioContext, uint16_t port)
    : _ioContext(ioContext)
    , _acceptor(ioContext, asio::ip::tcp::endpoint(asio::ip::tcp::v4(), port))
    , _isRunning(false)
    , _zoneManager(nullptr) {
    
    // SO_REUSEADDR 설정 (서버 재시작 시 즉시 포트 재사용)
    _acceptor.set_option(asio::socket_base::reuse_address(true));
    
    LogI("[TcpServer] Created on port {}", port);
}

TcpServer::~TcpServer() {
    Stop();
    LogI("[TcpServer] Destroyed");
}

void TcpServer::Start() {
    if (_isRunning) {
        return;
    }
    
    _isRunning = true;
    LogI("[TcpServer] Starting...");
    
    DoAccept();
}

void TcpServer::Stop() {
    if (!_isRunning) {
        return;
    }
    
    _isRunning = false;
    LogI("[TcpServer] Stopping...");
    
    _acceptor.close();
    _sessions.clear();
}

void TcpServer::DoAccept() {
    _acceptor.async_accept(
        [this](std::error_code ec, asio::ip::tcp::socket socket) {
            if (!ec) {
                auto endpoint = socket.remote_endpoint();
                LogI("[TcpServer] New connection from {}:{}",
                    endpoint.address().to_string(),
                    endpoint.port());
                
                // 새 세션 생성
                auto session = std::make_shared<Session>(std::move(socket));
                uint64_t sessionId = session->GetSessionId();
                
                // ZoneManager에 Session 등록
                if (_zoneManager) {
                    _zoneManager->RegisterSession(sessionId, session);
                    
                    // 패킷 라우터 설정
                    session->SetPacketRouter([this](uint64_t sid, const lm::common::Packet& packet) {
                        // TODO: 플레이어의 실제 Zone 찾기
                        // 현재는 로비로 고정
                        constexpr uint32_t ZONE_LOBBY = 1;
                        
                        auto* zone = _zoneManager->GetZone(ZONE_LOBBY);
                        if (zone) {
                            zone->EnqueuePacket(sid, packet);
                        }
                    });
                }
                
                _sessions.insert(session);
                session->Start();
                
                LogI("[TcpServer] Total sessions: {}", _sessions.size());
            } else {
                lm::common::LogE("[TcpServer] Accept error: {}", ec.message());
            }
            
            // 다음 연결 대기
            if (_isRunning) {
                DoAccept();
            }
        });
}

void TcpServer::RemoveSession(std::shared_ptr<Session> session) {
    _sessions.erase(session);
    LogI("[TcpServer] Session removed. Total sessions: {}", _sessions.size());
}

} // namespace lm::net
