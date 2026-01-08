#include "NetworkLib/Session.h"
#include <iostream>

namespace lm::net {

uint64_t Session::s_nextSessionId = 1;

Session::Session(asio::ip::tcp::socket socket)
    : _socket(std::move(socket))
    , _sessionId(s_nextSessionId++)
    , _isWriting(false) {
    
    using namespace lm::common;
    LogI("[Session {}] Created", _sessionId);
}

Session::~Session() {
    using namespace lm::common;
    LogI("[Session {}] Destroyed", _sessionId);
}

void Session::Start() {
    using namespace lm::common;
    LogI("[Session {}] Started", _sessionId);
    DoRead();
}

void Session::DoRead() {
    auto self(shared_from_this());
    
    _socket.async_read_some(
        asio::buffer(_readBuffer),
        [this, self](std::error_code ec, std::size_t length) {
            if (!ec) {
                using namespace lm::common;
                
                // 수신한 데이터를 불완전 데이터에 추가
                _incompleteData.insert(_incompleteData.end(),
                    _readBuffer.begin(),
                    _readBuffer.begin() + length);
                
                // 패킷 파싱
                while (_incompleteData.size() >= sizeof(lm::common::PacketHeader)) {
                    // 헤더 읽기
                    auto* header = reinterpret_cast<lm::common::PacketHeader*>(_incompleteData.data());
                    uint16_t packetSize = header->size;
                    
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

void Session::ProcessPacket(const lm::common::Packet& packet) {
    using namespace lm::common;
    
    LogI("[Session {}] Received packet: ID={}, Size={}",
        _sessionId,
        static_cast<uint16_t>(packet.GetPacketId()),
        packet.GetSize());
    
    // Echo: 받은 패킷을 그대로 돌려보냄
    SendPacket(packet);
}

void Session::SendPacket(const lm::common::Packet& packet) {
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
                using namespace lm::common;
                LogE("[Session {}] Write error: {}", _sessionId, ec.message());
                _socket.close();
            }
        });
}

} // namespace lm::net
