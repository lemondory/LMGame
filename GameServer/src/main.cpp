#include <iostream>
#include <nlohmann/json.hpp>
#include "Common/Logger.h"
#include "Common/Packet.h"
#include "Common/PacketId.h"
#include "NetworkLib/TcpServer.h"
#include "NetworkLib/WorkerThreadPool.h"
#include "GameServer/ZoneManager.h"
#include "GameServer/ZoneTypes.h"

// 네임스페이스 짧게 사용하기
using namespace lm::common;
using namespace lm::net;
using namespace lm::game;

int main() {
    // Logger 초기화
    Logger::Initialize("logs/server.log", true);
    
    LogI("=====================================");
    LogI("Game Server Starting...");
    LogI("=====================================");
    
    // Load configuration
    nlohmann::json config = {
        {"server", {
            {"name", "GameServer"},
            {"version", "1.0.0"},
            {"port", 8080},
            {"workerThreads", 4}
        }}
    };
    
    LogI("Server Name: {}", config["server"]["name"].get<std::string>());
    LogI("Version: {}", config["server"]["version"].get<std::string>());
    uint16_t port = config["server"]["port"].get<int>();
    size_t workerThreads = config["server"]["workerThreads"].get<int>();
    LogI("Port: {}", port);
    LogI("Worker Threads: {}", workerThreads);
    LogI("");
    
    try {
        // ZoneManager 생성
        ZoneManager zoneManager;
        
        // 테스트: 기본 Zone 생성
        auto* lobbyZone = zoneManager.GetZone(ZONE_LOBBY);
        auto* zone1 = zoneManager.GetZone(100);  // 던전 1
        auto* zone2 = zoneManager.GetZone(200);  // 필드 1
        
        LogI("Created {} zones", zoneManager.GetZoneCount());
        LogI("");
        
        // 테스트: Zone에 패킷 전송
        Packet testPacket(PacketId::LOGIN_REQUEST);
        lobbyZone->EnqueuePacket(1, testPacket);
        zone1->EnqueuePacket(2, testPacket);
        
        // ASIO IO Context 생성
        asio::io_context ioContext;
        
        // TCP 서버 생성 및 시작
        TcpServer server(ioContext, port);
        server.SetZoneManager(&zoneManager);  // ZoneManager 연결
        server.Start();
        
        // WorkerThreadPool 생성 및 시작 (멀티코어 활용)
        WorkerThreadPool workerPool(ioContext, workerThreads);
        workerPool.Start();
        
        LogI("Server started successfully!");
        LogI("Listening on port {}", port);
        LogI("Using {} worker threads", workerThreads);
        LogI("Press Enter to shutdown...");
        LogI("");
        
        // 종료 대기
        std::cin.get();
        
        LogI("Shutting down server...");
        server.Stop();
        ioContext.stop();
        
        // ZoneManager는 자동으로 소멸자에서 정리됨
        
        LogI("Server stopped");
        
    } catch (const std::exception& e) {
        LogE("Server error: {}", e.what());
        return 1;
    }
    
    LogI("Goodbye!");
    return 0;
}
