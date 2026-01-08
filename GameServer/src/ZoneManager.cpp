#include "GameServer/ZoneManager.h"
#include "NetworkLib/Session.h"

using namespace lm::common;

namespace lm::game {

ZoneManager::ZoneManager() {
    LogI("[ZoneManager] Created");
}

ZoneManager::~ZoneManager() {
    StopAll();
    LogI("[ZoneManager] Destroyed");
}

void ZoneManager::StartAll() {
    std::lock_guard<std::mutex> lock(_mutex);
    
    for (auto& [zoneId, zone] : _zones) {
        zone->Start();
    }
    
    LogI("[ZoneManager] Started {} zones", _zones.size());
}

void ZoneManager::StopAll() {
    std::lock_guard<std::mutex> lock(_mutex);
    
    for (auto& [zoneId, zone] : _zones) {
        zone->Stop();
    }
    
    LogI("[ZoneManager] Stopped all zones");
}

ZoneThread* ZoneManager::GetZone(ZoneId zoneId) {
    std::lock_guard<std::mutex> lock(_mutex);
    
    auto it = _zones.find(zoneId);
    if (it != _zones.end()) {
        return it->second.get();
    }
    
    // Zone이 없으면 새로 생성
    auto zone = std::make_unique<ZoneThread>(zoneId);
    
    // 응답 콜백 설정: Zone → Session
    zone->SetResponseCallback([this](uint64_t sessionId, const lm::common::Packet& packet) {
        auto session = FindSession(sessionId);
        if (session) {
            session->SendPacket(packet);
        } else {
            LogW("[ZoneManager] Session {} not found for response", sessionId);
        }
    });
    
    zone->Start();
    
    auto* zonePtr = zone.get();
    _zones[zoneId] = std::move(zone);
    
    LogI("[ZoneManager] Created new zone: {}", zoneId);
    
    return zonePtr;
}

bool ZoneManager::HasZone(ZoneId zoneId) const {
    std::lock_guard<std::mutex> lock(_mutex);
    return _zones.find(zoneId) != _zones.end();
}

size_t ZoneManager::GetZoneCount() const {
    std::lock_guard<std::mutex> lock(_mutex);
    return _zones.size();
}

void ZoneManager::RegisterSession(uint64_t sessionId, std::shared_ptr<lm::net::Session> session) {
    std::lock_guard<std::mutex> lock(_mutex);
    _sessions[sessionId] = session;
    LogD("[ZoneManager] Registered session {}", sessionId);
}

std::shared_ptr<lm::net::Session> ZoneManager::FindSession(uint64_t sessionId) const {
    std::lock_guard<std::mutex> lock(_mutex);
    auto it = _sessions.find(sessionId);
    if (it != _sessions.end()) {
        return it->second;
    }
    return nullptr;
}

void ZoneManager::UnregisterSession(uint64_t sessionId) {
    std::lock_guard<std::mutex> lock(_mutex);
    _sessions.erase(sessionId);
    LogD("[ZoneManager] Unregistered session {}", sessionId);
}

} // namespace lm::game
