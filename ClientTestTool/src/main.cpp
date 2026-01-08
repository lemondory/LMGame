#include <iostream>
#include <asio.hpp>
#include <thread>
#include <chrono>
#include "Common/Packet.h"
#include "Common/PacketId.h"
#include "Common/Logger.h"

using namespace lm::common;

class TestClient {
public:
    TestClient(asio::io_context& ioContext, const std::string& host, uint16_t port)
        : _socket(ioContext)
        , _host(host)
        , _port(port)
        , _connected(false) {
    }
    
    bool Connect() {
        try {
            asio::ip::tcp::resolver resolver(_socket.get_executor());
            auto endpoints = resolver.resolve(_host, std::to_string(_port));
            
            asio::connect(_socket, endpoints);
            _connected = true;
            
            LogI("[Client] Connected to {}:{}", _host, _port);
            return true;
        } catch (const std::exception& e) {
            LogE("[Client] Connection failed: {}", e.what());
            return false;
        }
    }
    
    void Disconnect() {
        if (_connected) {
            _socket.close();
            _connected = false;
            LogI("[Client] Disconnected");
        }
    }
    
    bool SendPacket(const Packet& packet) {
        if (!_connected) {
            LogE("[Client] Not connected");
            return false;
        }
        
        try {
            asio::write(_socket, asio::buffer(packet.GetData(), packet.GetSize()));
            LogI("[Client] Sent packet: ID={}, Size={}", 
                static_cast<uint16_t>(packet.GetPacketId()), 
                packet.GetSize());
            return true;
        } catch (const std::exception& e) {
            LogE("[Client] Send failed: {}", e.what());
            return false;
        }
    }
    
    bool ReceivePacket(Packet& outPacket, std::chrono::seconds timeout = std::chrono::seconds(5)) {
        if (!_connected) {
            LogE("[Client] Not connected");
            return false;
        }
        
        try {
            // 타임아웃 설정
            _socket.non_blocking(true);
            
            // 헤더 읽기 (타임아웃 포함)
            PacketHeader header;
            auto start = std::chrono::steady_clock::now();
            size_t bytesRead = 0;
            
            while (bytesRead < sizeof(PacketHeader)) {
                std::error_code ec;
                size_t n = _socket.read_some(
                    asio::buffer(reinterpret_cast<char*>(&header) + bytesRead, 
                                sizeof(PacketHeader) - bytesRead),
                    ec);
                
                if (ec == asio::error::would_block) {
                    // 타임아웃 체크
                    if (std::chrono::steady_clock::now() - start > timeout) {
                        LogE("[Client] Receive timeout");
                        _socket.non_blocking(false);
                        return false;
                    }
                    std::this_thread::sleep_for(std::chrono::milliseconds(10));
                    continue;
                } else if (ec) {
                    LogE("[Client] Receive error: {}", ec.message());
                    _socket.non_blocking(false);
                    return false;
                }
                
                bytesRead += n;
            }
            
            // 전체 패킷 읽기
            std::vector<uint8_t> buffer(header.size);
            std::memcpy(buffer.data(), &header, sizeof(PacketHeader));
            
            if (header.size > sizeof(PacketHeader)) {
                bytesRead = 0;
                size_t remaining = header.size - sizeof(PacketHeader);
                
                while (bytesRead < remaining) {
                    std::error_code ec;
                    size_t n = _socket.read_some(
                        asio::buffer(buffer.data() + sizeof(PacketHeader) + bytesRead, 
                                    remaining - bytesRead),
                        ec);
                    
                    if (ec == asio::error::would_block) {
                        if (std::chrono::steady_clock::now() - start > timeout) {
                            LogE("[Client] Receive timeout");
                            _socket.non_blocking(false);
                            return false;
                        }
                        std::this_thread::sleep_for(std::chrono::milliseconds(10));
                        continue;
                    } else if (ec) {
                        LogE("[Client] Receive error: {}", ec.message());
                        _socket.non_blocking(false);
                        return false;
                    }
                    
                    bytesRead += n;
                }
            }
            
            _socket.non_blocking(false);
            outPacket = Packet(buffer.data(), header.size);
            
            LogI("[Client] Received packet: ID={}, Size={}", 
                static_cast<uint16_t>(outPacket.GetPacketId()), 
                outPacket.GetSize());
            
            return true;
        } catch (const std::exception& e) {
            _socket.non_blocking(false);
            LogE("[Client] Receive failed: {}", e.what());
            return false;
        }
    }
    
    bool IsConnected() const { return _connected; }
    
private:
    asio::ip::tcp::socket _socket;
    std::string _host;
    uint16_t _port;
    bool _connected;
};

void TestEcho() {
    LogI("=== Echo Test ===");
    
    asio::io_context ioContext;
    TestClient client(ioContext, "127.0.0.1", 8080);
    
    if (!client.Connect()) {
        return;
    }
    
    // Echo 패킷 전송
    Packet sendPacket(PacketId::LOGIN_REQUEST);
    
    if (client.SendPacket(sendPacket)) {
        // 응답 대기
        Packet recvPacket;
        if (client.ReceivePacket(recvPacket)) {
            LogI("[Echo Test] Success! Received echo packet");
        }
    }
    
    client.Disconnect();
}

void TestMultiplePackets() {
    LogI("=== Multiple Packets Test ===");
    
    asio::io_context ioContext;
    TestClient client(ioContext, "127.0.0.1", 8080);
    
    if (!client.Connect()) {
        return;
    }
    
    // 여러 패킷 전송
    for (int i = 0; i < 5; ++i) {
        Packet sendPacket(PacketId::LOGIN_REQUEST);
        
        if (!client.SendPacket(sendPacket)) {
            break;
        }
        
        Packet recvPacket;
        if (!client.ReceivePacket(recvPacket)) {
            break;
        }
        
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
    
    client.Disconnect();
}

void TestConcurrentClients() {
    LogI("=== Concurrent Clients Test ===");
    
    const int CLIENT_COUNT = 10;
    std::vector<std::thread> threads;
    
    for (int i = 0; i < CLIENT_COUNT; ++i) {
        threads.emplace_back([i]() {
            asio::io_context ioContext;
            TestClient client(ioContext, "127.0.0.1", 8080);
            
            if (client.Connect()) {
                LogI("[Client {}] Connected", i);
                
                // 패킷 송수신
                Packet sendPacket(PacketId::LOGIN_REQUEST);
                if (client.SendPacket(sendPacket)) {
                    Packet recvPacket;
                    client.ReceivePacket(recvPacket);
                }
                
                std::this_thread::sleep_for(std::chrono::seconds(1));
                client.Disconnect();
            }
        });
    }
    
    for (auto& thread : threads) {
        thread.join();
    }
}

int main() {
    // Logger 초기화
    Logger::Initialize("logs/client.log", true);
    
    LogI("=====================================");
    LogI("Client Test Tool");
    LogI("=====================================");
    LogI("");
    
    try {
        // 테스트 선택
        std::cout << "Select test:\n";
        std::cout << "1. Echo Test\n";
        std::cout << "2. Multiple Packets Test\n";
        std::cout << "3. Concurrent Clients Test (10 clients)\n";
        std::cout << "4. All Tests\n";
        std::cout << "Enter choice: ";
        
        int choice;
        std::cin >> choice;
        
        switch (choice) {
        case 1:
            TestEcho();
            break;
        case 2:
            TestMultiplePackets();
            break;
        case 3:
            TestConcurrentClients();
            break;
        case 4:
            TestEcho();
            std::this_thread::sleep_for(std::chrono::seconds(1));
            TestMultiplePackets();
            std::this_thread::sleep_for(std::chrono::seconds(1));
            TestConcurrentClients();
            break;
        default:
            LogE("Invalid choice");
            break;
        }
        
    } catch (const std::exception& e) {
        LogE("Client error: {}", e.what());
        return 1;
    }
    
    LogI("Test completed");
    return 0;
}
