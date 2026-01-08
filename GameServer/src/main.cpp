#include <iostream>
#include <nlohmann/json.hpp>
#include "Common/Logger.h"
#include "Common/Packet.h"
#include "Common/PacketId.h"
#include "NetworkLib/TcpServer.h"

// 네임스페이스 짧게 사용하기
using namespace lm::common;
using namespace lm::net;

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
            {"port", 8080}
        }}
    };
    
    LogI("Server Name: {}", config["server"]["name"].get<std::string>());
    LogI("Version: {}", config["server"]["version"].get<std::string>());
    uint16_t port = config["server"]["port"].get<int>();
    LogI("Port: {}", port);
    LogI("");
    
    try {
        // ASIO IO Context 생성
        asio::io_context ioContext;
        
        // TCP 서버 생성 및 시작
        TcpServer server(ioContext, port);
        server.Start();
        
        LogI("Server started successfully!");
        LogI("Listening on port {}", port);
        LogI("Press Ctrl+C to shutdown...");
        LogI("");
        
        // IO Context 실행 (비동기 작업 처리)
        // 별도 스레드에서 실행
        std::thread ioThread([&ioContext]() {
            ioContext.run();
        });
        
        // 종료 대기
        std::cin.get();
        
        LogI("Shutting down server...");
        server.Stop();
        ioContext.stop();
        
        if (ioThread.joinable()) {
            ioThread.join();
        }
        
        LogI("Server stopped");
        
    } catch (const std::exception& e) {
        LogE("Server error: {}", e.what());
        return 1;
    }
    
    LogI("Goodbye!");
    return 0;
}
