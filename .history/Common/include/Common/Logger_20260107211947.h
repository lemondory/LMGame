#pragma once

#include <spdlog/spdlog.h>
#include <memory>
#include <string>

namespace lm::common {

/// 로거 래퍼 클래스
/// spdlog를 래핑하여 프로젝트 전반에서 일관된 로깅 제공
class Logger {
public:
    /// 로거 초기화
    static void Initialize(const std::string& logFile = "", bool consoleOutput = true);
    
    /// 로그 레벨 설정
    static void SetLevel(spdlog::level::level_enum level);
    
    /// Debug 로그
    template<typename... Args>
    static void Debug(const char* fmt, Args&&... args) {
        spdlog::debug(fmt, std::forward<Args>(args)...);
    }
    
    /// Info 로그
    template<typename... Args>
    static void Info(const char* fmt, Args&&... args) {
        spdlog::info(fmt, std::forward<Args>(args)...);
    }
    
    /// Warning 로그
    template<typename... Args>
    static void Warn(const char* fmt, Args&&... args) {
        spdlog::warn(fmt, std::forward<Args>(args)...);
    }
    
    /// Error 로그
    template<typename... Args>
    static void Error(const char* fmt, Args&&... args) {
        spdlog::error(fmt, std::forward<Args>(args)...);
    }
    
    /// Critical 로그
    template<typename... Args>
    static void Critical(const char* fmt, Args&&... args) {
        spdlog::critical(fmt, std::forward<Args>(args)...);
    }
};

} // namespace lm::common
