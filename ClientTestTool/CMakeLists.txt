cmake_minimum_required(VERSION 3.15)
project(ClientTestTool VERSION 1.0.0 LANGUAGES CXX)
project(ClientTestTool)

# 소스 파일
set(CLIENT_SOURCES
    src/main.cpp
)

# 실행 파일 생성
add_executable(ClientTestTool ${CLIENT_SOURCES})

# C++ 표준 설정
set_target_properties(ClientTestTool PROPERTIES
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED ON
)

# 인클루드 디렉터리
target_include_directories(ClientTestTool PRIVATE
    ${ASIO_INCLUDE_DIR}
)

# 라이브러리 링크
target_link_libraries(ClientTestTool PRIVATE
    Common
)

# Windows에서 소켓 라이브러리 링크
if(WIN32)
    target_link_libraries(ClientTestTool PRIVATE ws2_32 wsock32)
endif()

message(STATUS "ClientTestTool configured")
