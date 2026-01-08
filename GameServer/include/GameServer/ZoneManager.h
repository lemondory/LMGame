#pragma once

#include <map>
#include <mutex>
#include <memory>
#include "ZoneThread.h"
#include "Common/Logger.h"

namespace lm::net {
    class Session;
}

namespace lm::game {

/// Zone 관리자
/// 모든 ZoneThread를 생성/관리
class ZoneManager {
public:
    ZoneManager();
    ~ZoneManager();
    
    /// 모든 Zone 시작
    void StartAll();
    
    /// 모든 Zone 중지
    void StopAll();
    
    /// Zone 가져오기 (없으면 생성)
    ZoneThread* GetZone(ZoneId zoneId);
    
    /// Zone 존재 여부
    bool HasZone(ZoneId zoneId) const;
    
    /// 총 Zone 개수
    size_t GetZoneCount() const;
    
    /// Session 등록 (Zone에서 응답을 보낼 때 사용)
    void RegisterSession(uint64_t sessionId, std::shared_ptr<lm::net::Session> session);
    
    /// Session 찾기
    std::shared_ptr<lm::net::Session> FindSession(uint64_t sessionId) const;
    
    /// Session 제거
    void UnregisterSession(uint64_t sessionId);
    
    // TODO: 나중에 추가
    // void RemoveEmptyZones();  // 빈 Zone 정리
    // ZoneThread* FindLeastLoadedZone();  // 부하 분산
    
private:
    std::map<ZoneId, std::unique_ptr<ZoneThread>> _zones;
    std::map<uint64_t, std::shared_ptr<lm::net::Session>> _sessions;
    mutable std::mutex _mutex;
};

} // namespace lm::game
