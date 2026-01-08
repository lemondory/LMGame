#pragma once

#include <thread>
#include <queue>
#include <mutex>
#include <condition_variable>
#include <functional>
#include <atomic>
#include "Common/Packet.h"
#include "Common/Logger.h"
#include "ZoneTypes.h"
#include "PacketCallback.h"

namespace lm::game {

/// Zone에서 처리할 패킷 작업
struct ZonePacket {
    uint64_t sessionId;
    lm::common::Packet packet;
};

/// Zone 로직 스레드
/// 각 맵/존별로 독립적인 스레드에서 로직 처리
/// Lock-free: 같은 Zone의 모든 데이터는 이 스레드에서만 접근
class ZoneThread {
public:
    explicit ZoneThread(ZoneId zoneId);
    ~ZoneThread();
    
    /// Zone 시작
    void Start();
    
    /// Zone 중지
    void Stop();
    
    /// 패킷 추가 (네트워크 스레드에서 호출)
    void EnqueuePacket(uint64_t sessionId, const lm::common::Packet& packet);
    
    /// 응답 콜백 설정
    void SetResponseCallback(PacketResponseCallback callback) {
        _responseCallback = callback;
    }
    
    /// Zone ID
    ZoneId GetZoneId() const { return _zoneId; }
    
    /// 현재 플레이어 수
    int GetPlayerCount() const { return _playerCount; }
    
    /// 실행 중 여부
    bool IsRunning() const { return _running; }
    
    // TODO: 나중에 추가할 기능들
    // int GetMaxPlayers() const;
    // bool CanJoin() const;
    // void SetMaxPlayers(int max);
    
private:
    /// Zone 로직 루프
    void Run();
    
    /// 패킷 처리
    void ProcessPacket(const ZonePacket& zonePacket);
    
    /// Zone 업데이트 (게임 로직)
    void Update();
    
    /// 응답 전송
    void SendResponse(uint64_t sessionId, const lm::common::Packet& packet);
    
    ZoneId _zoneId;
    std::atomic<bool> _running;
    std::atomic<int> _playerCount;
    
    // 패킷 큐
    std::queue<ZonePacket> _packetQueue;
    std::mutex _queueMutex;
    std::condition_variable _queueCV;
    
    // Zone 스레드
    std::thread _thread;
    
    // 응답 콜백
    PacketResponseCallback _responseCallback;
    
    // TODO: Zone 데이터
    // std::map<uint64_t, Player*> _players;
    // std::vector<Monster*> _monsters;
    // etc.
};

} // namespace lm::game
