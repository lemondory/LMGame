cmake_minimum_required(VERSION 3.15)
project(ClientTestTool VERSION 1.0.0 LANGUAGES CXX)

# 소스 파일
set(CLIENTTESTTOOL_SOURCES
    src/main.cpp
    # src/TestClient.cpp
    # src/AutoTester.cpp
    # src/CommandInterface.cpp
)

# 헤더 파일
set(CLIENTTESTTOOL_HEADERS
    # include/ClientTestTool/TestClient.h
    # include/ClientTestTool/AutoTester.h
    # include/ClientTestTool/CommandInterface.h
)

# 실행 파일 생성
add_executable(ClientTestTool ${CLIENTTESTTOOL_SOURCES})

# 인클루드 디렉터리
target_include_directories(ClientTestTool PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# 라이브러리 링크
target_link_libraries(ClientTestTool PRIVATE
    Common
    NetworkLib
)

# 스크립트 파일 복사
file(COPY ${CMAKE_CURRENT_SOURCE_DIR}/scripts
     DESTINATION ${CMAKE_CURRENT_BINARY_DIR})

message(STATUS "ClientTestTool configured (not built yet)")
