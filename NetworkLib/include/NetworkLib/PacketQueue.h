#pragma once

#include <queue>
#include <mutex>
#include <condition_variable>
#include <functional>
#include <thread>
#include <vector>
#include "Common/Packet.h"
#include "Common/Logger.h"

namespace lm::net {

/// 패킷 처리 작업
struct PacketJob {
    uint64_t sessionId;
    lm::common::Packet packet;
    std::function<void(uint64_t, const lm::common::Packet&)> handler;
};

/// 패킷 처리 큐
/// 네트워크 스레드와 로직 스레드를 분리
class PacketQueue {
public:
    explicit PacketQueue(size_t workerCount = 2)
        : _running(false)
        , _workerCount(workerCount) {
        
        using namespace lm::common;
        LogI("[PacketQueue] Creating with {} workers", workerCount);
    }
    
    ~PacketQueue() {
        Stop();
    }
    
    /// 큐 시작
    void Start() {
        if (_running) {
            return;
        }
        
        _running = true;
        
        using namespace lm::common;
        
        for (size_t i = 0; i < _workerCount; ++i) {
            _workers.emplace_back([this, i]() {
                LogI("[PacketWorker {}] Started", i);
                ProcessLoop();
                LogI("[PacketWorker {}] Stopped", i);
            });
        }
        
        LogI("[PacketQueue] All {} workers started", _workerCount);
    }
    
    /// 큐 중지
    void Stop() {
        if (!_running) {
            return;
        }
        
        using namespace lm::common;
        LogI("[PacketQueue] Stopping workers...");
        
        _running = false;
        _cv.notify_all();
        
        for (auto& worker : _workers) {
            if (worker.joinable()) {
                worker.join();
            }
        }
        
        _workers.clear();
        LogI("[PacketQueue] All workers stopped");
    }
    
    /// 패킷 작업 추가
    void Enqueue(PacketJob job) {
        {
            std::lock_guard<std::mutex> lock(_mutex);
            _queue.push(std::move(job));
        }
        _cv.notify_one();
    }
    
    /// 대기 중인 작업 수
    size_t GetQueueSize() const {
        std::lock_guard<std::mutex> lock(_mutex);
        return _queue.size();
    }
    
private:
    void ProcessLoop() {
        while (_running) {
            PacketJob job;
            
            {
                std::unique_lock<std::mutex> lock(_mutex);
                _cv.wait(lock, [this] {
                    return !_running || !_queue.empty();
                });
                
                if (!_running && _queue.empty()) {
                    break;
                }
                
                if (!_queue.empty()) {
                    job = std::move(_queue.front());
                    _queue.pop();
                }
            }
            
            // 락 없이 처리
            if (job.handler) {
                try {
                    job.handler(job.sessionId, job.packet);
                } catch (const std::exception& e) {
                    using namespace lm::common;
                    LogE("[PacketQueue] Error processing packet: {}", e.what());
                }
            }
        }
    }
    
    bool _running;
    size_t _workerCount;
    std::queue<PacketJob> _queue;
    mutable std::mutex _mutex;
    std::condition_variable _cv;
    std::vector<std::thread> _workers;
};

} // namespace lm::net
