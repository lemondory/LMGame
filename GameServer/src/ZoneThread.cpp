#include "GameServer/ZoneThread.h"
#include <chrono>

using namespace lm::common;

namespace lm::game {

ZoneThread::ZoneThread(ZoneId zoneId)
    : _zoneId(zoneId)
    , _running(false)
    , _playerCount(0) {
    
    LogI("[Zone {}] Created", _zoneId);
}

ZoneThread::~ZoneThread() {
    Stop();
    LogI("[Zone {}] Destroyed", _zoneId);
}

void ZoneThread::Start() {
    if (_running) {
        return;
    }
    
    _running = true;
    _thread = std::thread(&ZoneThread::Run, this);
    
    LogI("[Zone {}] Started", _zoneId);
}

void ZoneThread::Stop() {
    if (!_running) {
        return;
    }
    
    _running = false;
    _queueCV.notify_all();
    
    if (_thread.joinable()) {
        _thread.join();
    }
    
    LogI("[Zone {}] Stopped", _zoneId);
}

void ZoneThread::EnqueuePacket(uint64_t sessionId, const lm::common::Packet& packet) {
    {
        std::lock_guard<std::mutex> lock(_queueMutex);
        _packetQueue.push({sessionId, packet});
    }
    _queueCV.notify_one();
}

void ZoneThread::Run() {
    LogI("[Zone {}] Main loop started", _zoneId);
    
    auto lastUpdate = std::chrono::steady_clock::now();
    const auto updateInterval = std::chrono::milliseconds(50); // 20 FPS
    
    while (_running) {
        // 패킷 처리
        {
            std::unique_lock<std::mutex> lock(_queueMutex);
            
            // 패킷이 있거나 종료 신호가 올 때까지 대기
            _queueCV.wait_for(lock, updateInterval, [this] {
                return !_running || !_packetQueue.empty();
            });
            
            // 큐에 있는 모든 패킷 처리
            while (!_packetQueue.empty() && _running) {
                auto zonePacket = _packetQueue.front();
                _packetQueue.pop();
                
                // Lock을 풀고 처리 (다른 스레드가 큐에 추가 가능)
                lock.unlock();
                ProcessPacket(zonePacket);
                lock.lock();
            }
        }
        
        // Zone 업데이트 (일정 간격)
        auto now = std::chrono::steady_clock::now();
        if (now - lastUpdate >= updateInterval) {
            Update();
            lastUpdate = now;
        }
    }
    
    LogI("[Zone {}] Main loop ended", _zoneId);
}

void ZoneThread::ProcessPacket(const ZonePacket& zonePacket) {
    // 패킷 처리 (Lock-free!)
    // 이 Zone의 모든 데이터는 이 스레드에서만 접근
    
    LogD("[Zone {}] Processing packet from session {}: ID={}", 
        _zoneId, 
        zonePacket.sessionId,
        static_cast<uint16_t>(zonePacket.packet.GetPacketId()));
    
    // TODO: 실제 패킷 처리 로직
    // switch (packet.GetPacketId()) {
    //     case PacketId::MOVE_REQUEST:
    //         HandleMove(sessionId, packet);
    //         break;
    //     ...
    // }
    
    // 현재는 Echo: 받은 패킷을 그대로 돌려보냄
    SendResponse(zonePacket.sessionId, zonePacket.packet);
}

void ZoneThread::SendResponse(uint64_t sessionId, const lm::common::Packet& packet) {
    if (_responseCallback) {
        _responseCallback(sessionId, packet);
    }
}

void ZoneThread::Update() {
    // Zone 게임 로직 업데이트
    // 몬스터 AI, 스킬 쿨타임, 버프/디버프 등
    
    // TODO: 실제 게임 로직
    // UpdateMonsters();
    // UpdateSkills();
    // UpdateBuffs();
    
    // LogD("[Zone {}] Update (Players: {})", _zoneId, _playerCount.load());
}

} // namespace lm::game
