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
    
    // ========== 긴 이름 메서드 ==========
    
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
    
    // ========== 짧은 이름 메서드 (편의성) ==========
    
    /// Debug 로그 (짧은 이름)
    template<typename... Args>
    static void D(const char* fmt, Args&&... args) {
        Debug(fmt, std::forward<Args>(args)...);
    }
    
    /// Info 로그 (짧은 이름)
    template<typename... Args>
    static void I(const char* fmt, Args&&... args) {
        Info(fmt, std::forward<Args>(args)...);
    }
    
    /// Warning 로그 (짧은 이름)
    template<typename... Args>
    static void W(const char* fmt, Args&&... args) {
        Warn(fmt, std::forward<Args>(args)...);
    }
    
    /// Error 로그 (짧은 이름)
    template<typename... Args>
    static void E(const char* fmt, Args&&... args) {
        Error(fmt, std::forward<Args>(args)...);
    }
    
    /// Critical 로그 (짧은 이름)
    template<typename... Args>
    static void C(const char* fmt, Args&&... args) {
        Critical(fmt, std::forward<Args>(args)...);
    }
};

// ========== 전역 함수 (가장 편리!) ==========

/// Debug 로그 전역 함수
template<typename... Args>
inline void LogD(const char* fmt, Args&&... args) {
    Logger::Debug(fmt, std::forward<Args>(args)...);
}

/// Info 로그 전역 함수
template<typename... Args>
inline void LogI(const char* fmt, Args&&... args) {
    Logger::Info(fmt, std::forward<Args>(args)...);
}

/// Warning 로그 전역 함수
template<typename... Args>
inline void LogW(const char* fmt, Args&&... args) {
    Logger::Warn(fmt, std::forward<Args>(args)...);
}

/// Error 로그 전역 함수
template<typename... Args>
inline void LogE(const char* fmt, Args&&... args) {
    Logger::Error(fmt, std::forward<Args>(args)...);
}

/// Critical 로그 전역 함수
template<typename... Args>
inline void LogC(const char* fmt, Args&&... args) {
    Logger::Critical(fmt, std::forward<Args>(args)...);
}

} // namespace lm::common
