#pragma once

#include <vector>
#include <mutex>
#include <memory>

namespace lm::common {

/// 객체 풀 (Object Pool)
/// 재사용 가능한 객체를 미리 할당하여 메모리 할당/해제 오버헤드 제거
template<typename T>
class ObjectPool {
public:
    explicit ObjectPool(size_t initialSize = 100, size_t maxSize = 10000)
        : _maxSize(maxSize) {
        _pool.reserve(initialSize);
        for (size_t i = 0; i < initialSize; ++i) {
            _pool.push_back(std::make_unique<T>());
        }
    }
    
    ~ObjectPool() = default;
    
    /// 객체 획득
    std::unique_ptr<T> Acquire() {
        std::lock_guard<std::mutex> lock(_mutex);
        
        if (!_pool.empty()) {
            auto obj = std::move(_pool.back());
            _pool.pop_back();
            return obj;
        }
        
        // 풀이 비어있으면 새로 생성
        return std::make_unique<T>();
    }
    
    /// 객체 반환
    void Release(std::unique_ptr<T> obj) {
        std::lock_guard<std::mutex> lock(_mutex);
        
        // 최대 크기를 초과하지 않도록
        if (_pool.size() < _maxSize) {
            _pool.push_back(std::move(obj));
        }
        // 초과하면 자동 삭제 (unique_ptr 소멸)
    }
    
    /// 현재 풀 크기
    size_t GetPoolSize() const {
        std::lock_guard<std::mutex> lock(_mutex);
        return _pool.size();
    }
    
private:
    std::vector<std::unique_ptr<T>> _pool;
    size_t _maxSize;
    mutable std::mutex _mutex;
};

/// 버퍼 풀 (고정 크기 버퍼)
class BufferPool {
public:
    struct Buffer {
        std::vector<uint8_t> data;
        
        Buffer(size_t size) : data(size) {}
        
        void Reset() {
            // 크기는 유지하고 내용만 초기화
            std::fill(data.begin(), data.end(), 0);
        }
    };
    
    explicit BufferPool(size_t bufferSize = 8192, size_t poolSize = 100)
        : _bufferSize(bufferSize) {
        _pool.reserve(poolSize);
        for (size_t i = 0; i < poolSize; ++i) {
            _pool.push_back(std::make_unique<Buffer>(bufferSize));
        }
    }
    
    std::unique_ptr<Buffer> Acquire() {
        std::lock_guard<std::mutex> lock(_mutex);
        
        if (!_pool.empty()) {
            auto buffer = std::move(_pool.back());
            _pool.pop_back();
            return buffer;
        }
        
        return std::make_unique<Buffer>(_bufferSize);
    }
    
    void Release(std::unique_ptr<Buffer> buffer) {
        std::lock_guard<std::mutex> lock(_mutex);
        
        buffer->Reset();
        _pool.push_back(std::move(buffer));
    }
    
private:
    size_t _bufferSize;
    std::vector<std::unique_ptr<Buffer>> _pool;
    mutable std::mutex _mutex;
};

} // namespace lm::common
