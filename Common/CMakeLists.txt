cmake_minimum_required(VERSION 3.15)
project(Common VERSION 1.0.0 LANGUAGES CXX)

# 소스 파일
set(COMMON_SOURCES
    src/Logger.cpp
)

# 헤더 파일
set(COMMON_HEADERS
    include/Common/Packet.h
    include/Common/PacketId.h
    include/Common/Logger.h
    include/Common/ObjectPool.h
)

# 정적 라이브러리 생성
add_library(Common STATIC ${COMMON_SOURCES} ${COMMON_HEADERS})

# 인클루드 디렉터리 설정
target_include_directories(Common PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${JSON_INCLUDE_DIR}
    ${SPDLOG_INCLUDE_DIR}
)

# C++ 표준
target_compile_features(Common PUBLIC cxx_std_17)

message(STATUS "Common library configured")
