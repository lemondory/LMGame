#include "NetworkLib/Session.h"
#include <iostream>

using namespace lm::common;

namespace lm::net {

uint64_t Session::s_nextSessionId = 1;

Session::Session(asio::ip::tcp::socket socket)
    : _socket(std::move(socket))
    , _timeoutTimer(_socket.get_executor())
    , _timeoutDuration(30)  // 30초 타임아웃
    , _sessionId(s_nextSessionId++)
    , _isWriting(false)
    , _packetRouter(nullptr) {
    
    LogI("[Session {}] Created", _sessionId);
}

Session::~Session() {
    _timeoutTimer.cancel();
    LogI("[Session {}] Destroyed", _sessionId);
}

void Session::ConfigureSocket() {
    try {
        // TCP_NODELAY: Nagle 알고리즘 비활성화 (지연 제거)
        _socket.set_option(asio::ip::tcp::no_delay(true));
        
        // Socket 버퍼 크기 증가 (처리량 향상)
        _socket.set_option(asio::socket_base::send_buffer_size(262144));    // 256KB
        _socket.set_option(asio::socket_base::receive_buffer_size(262144)); // 256KB
        
        // Keep-Alive 활성화
        _socket.set_option(asio::socket_base::keep_alive(true));
        
        LogD("[Session {}] Socket options configured", _sessionId);
    } catch (const std::exception& e) {
        LogW("[Session {}] Failed to set socket options: {}", _sessionId, e.what());
    }
}

void Session::Start() {
    LogI("[Session {}] Started", _sessionId);
    
    // Socket 옵션 설정
    ConfigureSocket();
    
    // 타임아웃 타이머 시작
    ResetTimeout();
    
    // 읽기 시작
    DoRead();
}

void Session::ResetTimeout() {
    auto self(shared_from_this());
    
    _timeoutTimer.expires_after(_timeoutDuration);
    _timeoutTimer.async_wait([this, self](const std::error_code& ec) {
        OnTimeout(ec);
    });
}

void Session::OnTimeout(const std::error_code& ec) {
    if (!ec) {
        LogW("[Session {}] Connection timeout. Closing...", _sessionId);
        _socket.close();
    }
}

void Session::DoRead() {
    auto self(shared_from_this());
    
    _socket.async_read_some(
        asio::buffer(_readBuffer),
        [this, self](std::error_code ec, std::size_t length) {
            if (!ec) {
                // 타임아웃 리셋 (활동 감지)
                ResetTimeout();
                
                // 수신한 데이터를 불완전 데이터에 추가
                _incompleteData.insert(_incompleteData.end(),
                    _readBuffer.begin(),
                    _readBuffer.begin() + length);
                
                // 불완전 데이터 크기 제한 체크
                if (_incompleteData.size() > MAX_INCOMPLETE_DATA_SIZE) {
                    LogE("[Session {}] Incomplete data overflow: {} bytes. Closing connection.",
                        _sessionId, _incompleteData.size());
                    _socket.close();
                    return;
                }
                
                // 패킷 파싱
                while (_incompleteData.size() >= sizeof(PacketHeader)) {
                    // 헤더 읽기
                    auto* header = reinterpret_cast<PacketHeader*>(_incompleteData.data());
                    uint16_t packetSize = header->size;
                    
                    // 패킷 크기 검증
                    if (packetSize < MIN_PACKET_SIZE) {
                        LogE("[Session {}] Invalid packet size (too small): {} bytes. Closing connection.",
                            _sessionId, packetSize);
                        _socket.close();
                        return;
                    }
                    
                    if (packetSize > MAX_PACKET_SIZE) {
                        LogE("[Session {}] Invalid packet size (too large): {} bytes. Closing connection.",
                            _sessionId, packetSize);
                        _socket.close();
                        return;
                    }
                    
                    // 전체 패킷이 도착했는지 확인
                    if (_incompleteData.size() >= packetSize) {
                        // 패킷 생성
                        Packet packet(_incompleteData.data(), packetSize);
                        
                        // 패킷 처리
                        ProcessPacket(packet);
                        
                        // 처리된 데이터 제거
                        _incompleteData.erase(_incompleteData.begin(), _incompleteData.begin() + packetSize);
                    } else {
                        // 아직 전체 패킷이 도착하지 않음
                        break;
                    }
                }
                
                // 계속 읽기
                DoRead();
            } else {
                LogW("[Session {}] Read error: {}", _sessionId, ec.message());
                _socket.close();
            }
        });
}

void Session::ProcessPacket(const Packet& packet) {
    LogI("[Session {}] Received packet: ID={}, Size={}",
        _sessionId,
        static_cast<uint16_t>(packet.GetPacketId()),
        packet.GetSize());
    
    // 패킷 라우터를 통해 Zone으로 전달
    if (_packetRouter) {
        _packetRouter(_sessionId, packet);
    } else {
        // 라우터가 없으면 Echo (테스트용)
        LogW("[Session {}] No packet router, echoing packet", _sessionId);
        SendPacket(packet);
    }
}

void Session::SendPacket(const Packet& packet) {
    auto self(shared_from_this());
    
    asio::post(_socket.get_executor(), [this, self, packet]() {
        _writeQueue.push_back(packet);
        if (!_isWriting) {
            DoWrite();
        }
    });
}

void Session::DoWrite() {
    if (_writeQueue.empty()) {
        _isWriting = false;
        return;
    }
    
    _isWriting = true;
    auto self(shared_from_this());
    
    const auto& packet = _writeQueue.front();
    
    asio::async_write(_socket,
        asio::buffer(packet.GetData(), packet.GetSize()),
        [this, self](std::error_code ec, std::size_t /*length*/) {
            if (!ec) {
                _writeQueue.erase(_writeQueue.begin());
                DoWrite();  // 다음 패킷 전송
            } else {
                LogE("[Session {}] Write error: {}", _sessionId, ec.message());
                _socket.close();
            }
        });
}

} // namespace lm::net
