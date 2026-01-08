#include <iostream>
#include <string>
#include <spdlog/spdlog.h>

int main() {
    // Configure spdlog
    spdlog::set_pattern("[%Y-%m-%d %H:%M:%S] [%^%l%$] %v");
    
    spdlog::info("=====================================");
    spdlog::info("Client Test Tool");
    spdlog::info("=====================================");
    spdlog::info("Version: 1.0.0");
    spdlog::info("");
    
    spdlog::info("Available commands:");
    spdlog::info("  connect <host> <port>  - Connect to server");
    spdlog::info("  login <user> <pass>    - Login to server");
    spdlog::info("  help                   - Show help");
    spdlog::info("  exit                   - Exit program");
    spdlog::info("");
    
    spdlog::warn("Interactive mode not yet implemented");
    spdlog::info("This is a placeholder version for build testing");
    spdlog::info("");
    
    // Simple command loop placeholder
    std::string input;
    while (true) {
        std::cout << "> ";
        std::getline(std::cin, input);
        
        if (input == "exit" || input == "quit") {
            spdlog::info("Exiting...");
            break;
        } else if (input == "help") {
            spdlog::info("Commands: connect, login, help, exit");
        } else if (input.empty()) {
            continue;
        } else {
            spdlog::warn("Command not implemented yet: {}", input);
        }
    }
    
    spdlog::info("Goodbye!");
    return 0;
}
