#include <iostream>
#include <nlohmann/json.hpp>
#include "Common/Logger.h"
#include "Common/Packet.h"
#include "Common/PacketId.h"

// 네임스페이스 짧게 사용하기
using namespace lm::common;

int main() {
    // Logger 초기화
    Logger::Initialize("logs/server.log", true);
    
    // 방법 1: 긴 이름
    Logger::Info("=====================================");
    Logger::Info("Game Server Starting...");
    Logger::Info("=====================================");
    
    // Load configuration
    nlohmann::json config = {
        {"server", {
            {"name", "GameServer"},
            {"version", "1.0.0"},
            {"port", 8080}
        }}
    };
    
    // 방법 2: 짧은 메서드명
    Logger::I("Server Name: {}", config["server"]["name"].get<std::string>());
    Logger::I("Version: {}", config["server"]["version"].get<std::string>());
    Logger::I("Port: {}", config["server"]["port"].get<int>());
    Logger::I("");
    
    // 방법 3: 전역 함수 (가장 편리!)
    LogI("Testing Common Module...");
    
    // 패킷 생성 테스트
    Packet packet(PacketId::LOGIN_REQUEST);
    std::string testData = "Hello, Server!";
    packet.AppendData(testData.c_str(), testData.size());
    
    LogI("Packet created:");
    LogI("  - Packet ID: {}", static_cast<uint16_t>(packet.GetPacketId()));
    LogI("  - Packet Size: {}", packet.GetSize());
    LogI("  - Payload Size: {}", packet.GetPayloadSize());
    LogI("");
    
    // 다양한 로그 레벨 테스트
    LogD("This is a debug message");
    LogI("Server initialized successfully!");
    LogW("Waiting for implementation...");
    LogE("This is an error example (not real error)");
    
    LogI("Press Enter to shutdown server...");
    std::cin.get();
    
    LogI("Server shutting down...");
    LogI("Goodbye!");
    
    return 0;
}
