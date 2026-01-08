#include <iostream>
#include <nlohmann/json.hpp>
#include "Common/Logger.h"
#include "Common/Packet.h"
#include "Common/PacketId.h"

int main() {
    // Logger 초기화
    common::Logger::Initialize("logs/server.log", true);
    
    common::Logger::Info("=====================================");
    common::Logger::Info("Game Server Starting...");
    common::Logger::Info("=====================================");
    
    // Load configuration
    nlohmann::json config = {
        {"server", {
            {"name", "GameServer"},
            {"version", "1.0.0"},
            {"port", 8080}
        }}
    };
    
    common::Logger::Info("Server Name: {}", config["server"]["name"].get<std::string>());
    common::Logger::Info("Version: {}", config["server"]["version"].get<std::string>());
    common::Logger::Info("Port: {}", config["server"]["port"].get<int>());
    common::Logger::Info("");
    
    // Packet 테스트
    common::Logger::Info("Testing Common Module...");
    
    // 패킷 생성 테스트
    common::Packet packet(common::PacketId::LOGIN_REQUEST);
    std::string testData = "Hello, Server!";
    packet.AppendData(testData.c_str(), testData.size());
    
    common::Logger::Info("Packet created:");
    common::Logger::Info("  - Packet ID: {}", static_cast<uint16_t>(packet.GetPacketId()));
    common::Logger::Info("  - Packet Size: {}", packet.GetSize());
    common::Logger::Info("  - Payload Size: {}", packet.GetPayloadSize());
    
    common::Logger::Info("");
    common::Logger::Info("Server initialized successfully!");
    common::Logger::Warn("Waiting for implementation...");
    common::Logger::Info("Press Enter to shutdown server...");
    
    std::cin.get();
    
    common::Logger::Info("Server shutting down...");
    common::Logger::Info("Goodbye!");
    
    return 0;
}
