#include <iostream>
#include <nlohmann/json.hpp>
#include "Common/Logger.h"
#include "Common/Packet.h"
#include "Common/PacketId.h"

int main() {
    // Logger 초기화
    lm::common::Logger::Initialize("logs/server.log", true);
    
    lm::common::Logger::Info("=====================================");
    lm::common::Logger::Info("Game Server Starting...");
    lm::common::Logger::Info("=====================================");
    
    // Load configuration
    nlohmann::json config = {
        {"server", {
            {"name", "GameServer"},
            {"version", "1.0.0"},
            {"port", 8080}
        }}
    };
    
    lm::common::Logger::Info("Server Name: {}", config["server"]["name"].get<std::string>());
    lm::common::Logger::Info("Version: {}", config["server"]["version"].get<std::string>());
    lm::common::Logger::Info("Port: {}", config["server"]["port"].get<int>());
    lm::common::Logger::Info("");
    
    // Packet 테스트
    lm::common::Logger::Info("Testing Common Module...");
    
    // 패킷 생성 테스트
    lm::common::Packet packet(lm::common::PacketId::LOGIN_REQUEST);
    std::string testData = "Hello, Server!";
    packet.AppendData(testData.c_str(), testData.size());
    
    lm::common::Logger::Info("Packet created:");
    lm::common::Logger::Info("  - Packet ID: {}", static_cast<uint16_t>(packet.GetPacketId()));
    lm::common::Logger::Info("  - Packet Size: {}", packet.GetSize());
    lm::common::Logger::Info("  - Payload Size: {}", packet.GetPayloadSize());
    
    lm::common::Logger::Info("");
    lm::common::Logger::Info("Server initialized successfully!");
    lm::common::Logger::Warn("Waiting for implementation...");
    lm::common::Logger::Info("Press Enter to shutdown server...");
    
    std::cin.get();
    
    lm::common::Logger::Info("Server shutting down...");
    lm::common::Logger::Info("Goodbye!");
    
    return 0;
}
