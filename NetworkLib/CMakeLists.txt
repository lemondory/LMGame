cmake_minimum_required(VERSION 3.15)
project(NetworkLib VERSION 1.0.0 LANGUAGES CXX)

# 소스 파일
set(NETWORKLIB_SOURCES
    src/Session.cpp
    src/TcpServer.cpp
)

# 헤더 파일
set(NETWORKLIB_HEADERS
    include/NetworkLib/Session.h
    include/NetworkLib/TcpServer.h
    include/NetworkLib/WorkerThreadPool.h
    include/NetworkLib/PacketQueue.h
)

# 정적 라이브러리 생성
add_library(NetworkLib STATIC ${NETWORKLIB_SOURCES} ${NETWORKLIB_HEADERS})

# 인클루드 디렉터리 설정
target_include_directories(NetworkLib PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${ASIO_INCLUDE_DIR}
    ${CMAKE_SOURCE_DIR}/GameServer/include
)

# Common 라이브러리 링크
target_link_libraries(NetworkLib PUBLIC Common)

# Windows 소켓 라이브러리
if(WIN32)
    target_link_libraries(NetworkLib PUBLIC ws2_32 wsock32)
endif()

# C++ 표준
target_compile_features(NetworkLib PUBLIC cxx_std_17)

message(STATUS "NetworkLib configured")
