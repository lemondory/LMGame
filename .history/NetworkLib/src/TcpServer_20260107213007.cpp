#include "NetworkLib/TcpServer.h"
#include "Common/Logger.h"

namespace lm::net {

TcpServer::TcpServer(asio::io_context& ioContext, uint16_t port)
    : _ioContext(ioContext)
    , _acceptor(ioContext, asio::ip::tcp::endpoint(asio::ip::tcp::v4(), port))
    , _isRunning(false) {
    
    using namespace lm::common;
    LogI("[TcpServer] Created on port {}", port);
}

TcpServer::~TcpServer() {
    Stop();
    using namespace lm::common;
    LogI("[TcpServer] Destroyed");
}

void TcpServer::Start() {
    if (_isRunning) {
        return;
    }
    
    _isRunning = true;
    using namespace lm::common;
    LogI("[TcpServer] Starting...");
    
    DoAccept();
}

void TcpServer::Stop() {
    if (!_isRunning) {
        return;
    }
    
    _isRunning = false;
    using namespace lm::common;
    LogI("[TcpServer] Stopping...");
    
    _acceptor.close();
    _sessions.clear();
}

void TcpServer::DoAccept() {
    _acceptor.async_accept(
        [this](std::error_code ec, asio::ip::tcp::socket socket) {
            if (!ec) {
                using namespace lm::common;
                
                auto endpoint = socket.remote_endpoint();
                LogI("[TcpServer] New connection from {}:{}",
                    endpoint.address().to_string(),
                    endpoint.port());
                
                // 새 세션 생성
                auto session = std::make_shared<Session>(std::move(socket));
                _sessions.insert(session);
                session->Start();
                
                LogI("[TcpServer] Total sessions: {}", _sessions.size());
            } else {
                LogE("[TcpServer] Accept error: {}", ec.message());
            }
            
            // 다음 연결 대기
            if (_isRunning) {
                DoAccept();
            }
        });
}

void TcpServer::RemoveSession(std::shared_ptr<Session> session) {
    _sessions.erase(session);
    using namespace lm::common;
    LogI("[TcpServer] Session removed. Total sessions: {}", _sessions.size());
}

} // namespace lm::net
