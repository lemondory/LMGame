#pragma once

#include <asio.hpp>
#include <thread>
#include <vector>
#include "Common/Logger.h"

namespace lm::net {

/// 작업자 스레드 풀
/// io_context를 여러 스레드에서 실행하여 멀티코어 활용
class WorkerThreadPool {
public:
    explicit WorkerThreadPool(asio::io_context& ioContext, size_t threadCount = 0)
        : _ioContext(ioContext)
        , _threadCount(threadCount == 0 ? std::thread::hardware_concurrency() : threadCount) {
        
        using namespace lm::common;
        LogI("[WorkerThreadPool] Creating {} worker threads", _threadCount);
    }
    
    ~WorkerThreadPool() {
        Stop();
    }
    
    /// 스레드 풀 시작
    void Start() {
        using namespace lm::common;
        
        for (size_t i = 0; i < _threadCount; ++i) {
            _threads.emplace_back([this, i]() {
                LogI("[WorkerThread {}] Started", i);
                _ioContext.run();
                LogI("[WorkerThread {}] Stopped", i);
            });
        }
        
        LogI("[WorkerThreadPool] All {} threads started", _threadCount);
    }
    
    /// 스레드 풀 중지
    void Stop() {
        if (_threads.empty()) {
            return;
        }
        
        using namespace lm::common;
        LogI("[WorkerThreadPool] Stopping {} threads...", _threadCount);
        
        for (auto& thread : _threads) {
            if (thread.joinable()) {
                thread.join();
            }
        }
        
        _threads.clear();
        LogI("[WorkerThreadPool] All threads stopped");
    }
    
    /// 스레드 개수
    size_t GetThreadCount() const {
        return _threadCount;
    }
    
private:
    asio::io_context& _ioContext;
    size_t _threadCount;
    std::vector<std::thread> _threads;
};

} // namespace lm::net
