#pragma once

#include <cstdint>
#include <vector>
#include <cstring>
#include "PacketId.h"

namespace lm::common {

/// 패킷 크기 제한
constexpr uint16_t MIN_PACKET_SIZE = sizeof(uint16_t) * 2;  // size + id = 4 bytes
constexpr uint16_t MAX_PACKET_SIZE = 8192;  // 8KB
constexpr uint32_t MAX_INCOMPLETE_DATA_SIZE = 32768;  // 32KB

/// 패킷 헤더
#pragma pack(push, 1)
struct PacketHeader {
    uint16_t size;  // 전체 패킷 크기 (헤더 포함)
    uint16_t id;    // 패킷 ID
    
    PacketHeader() : size(0), id(static_cast<uint16_t>(PacketId::ERROR_RESPONSE)) {}
    PacketHeader(uint16_t s, uint16_t i) : size(s), id(i) {}
};
#pragma pack(pop)

static_assert(sizeof(PacketHeader) == 4, "PacketHeader must be 4 bytes");

/// 패킷 버퍼 클래스
/// 패킷 데이터를 저장하고 관리
class Packet {
public:
    Packet() : _data() {
        // 헤더 공간 확보
        _data.resize(sizeof(PacketHeader));
    }
    
    explicit Packet(PacketId id) : _data() {
        _data.resize(sizeof(PacketHeader));
        SetPacketId(id);
    }
    
    /// 데이터로부터 패킷 생성
    Packet(const uint8_t* data, size_t size) : _data(data, data + size) {}
    
    /// 패킷 ID 설정
    void SetPacketId(PacketId id) {
        auto* header = GetHeader();
        header->id = static_cast<uint16_t>(id);
        UpdateSize();
    }
    
    /// 패킷 ID 가져오기
    PacketId GetPacketId() const {
        const auto* header = GetHeader();
        return static_cast<PacketId>(header->id);
    }
    
    /// 패킷 크기 가져오기
    uint16_t GetSize() const {
        const auto* header = GetHeader();
        return header->size;
    }
    
    /// 페이로드 데이터 추가
    void AppendData(const void* data, size_t size) {
        const uint8_t* bytes = static_cast<const uint8_t*>(data);
        _data.insert(_data.end(), bytes, bytes + size);
        UpdateSize();
    }
    
    /// 페이로드 데이터 가져오기
    const uint8_t* GetPayload() const {
        if (_data.size() <= sizeof(PacketHeader)) {
            return nullptr;
        }
        return _data.data() + sizeof(PacketHeader);
    }
    
    /// 페이로드 크기 가져오기
    size_t GetPayloadSize() const {
        if (_data.size() <= sizeof(PacketHeader)) {
            return 0;
        }
        return _data.size() - sizeof(PacketHeader);
    }
    
    /// 전체 데이터 가져오기
    const uint8_t* GetData() const {
        return _data.data();
    }
    
    /// 데이터 버퍼 가져오기
    std::vector<uint8_t>& GetBuffer() {
        return _data;
    }
    
    const std::vector<uint8_t>& GetBuffer() const {
        return _data;
    }
    
    /// 패킷 초기화
    void Clear() {
        _data.clear();
        _data.resize(sizeof(PacketHeader));
    }
    
private:
    /// 헤더 포인터 가져오기
    PacketHeader* GetHeader() {
        return reinterpret_cast<PacketHeader*>(_data.data());
    }
    
    const PacketHeader* GetHeader() const {
        return reinterpret_cast<const PacketHeader*>(_data.data());
    }
    
    /// 패킷 크기 업데이트
    void UpdateSize() {
        auto* header = GetHeader();
        header->size = static_cast<uint16_t>(_data.size());
    }
    
    std::vector<uint8_t> _data;
};

} // namespace lm::common
