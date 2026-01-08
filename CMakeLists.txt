cmake_minimum_required(VERSION 3.15)
project(GameServerProject VERSION 1.0.0 LANGUAGES CXX)

# C++ 표준 설정
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 빌드 타입 기본값 설정 (Debug)
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug)
endif()

# 컴파일러 옵션
if(MSVC)
    add_compile_options(/W4 /WX- /utf-8)
    add_compile_definitions(_WIN32_WINNT=0x0A00)  # Windows 10
else()
    add_compile_options(-Wall -Wextra -pedantic)
endif()

# ThirdParty 라이브러리 인클루드 경로 설정
set(THIRD_PARTY_DIR ${CMAKE_SOURCE_DIR}/ThirdParty)

# ASIO 헤더 온리 라이브러리 설정
set(ASIO_INCLUDE_DIR ${THIRD_PARTY_DIR}/asio/include)
add_compile_definitions(ASIO_STANDALONE)
add_compile_definitions(ASIO_HAS_STD_ADDRESSOF)
add_compile_definitions(ASIO_HAS_STD_ARRAY)
add_compile_definitions(ASIO_HAS_CSTDINT)
add_compile_definitions(ASIO_HAS_STD_SHARED_PTR)
add_compile_definitions(ASIO_HAS_STD_TYPE_TRAITS)

# nlohmann-json 헤더 온리 라이브러리 설정
set(JSON_INCLUDE_DIR ${THIRD_PARTY_DIR}/json/include)

# spdlog 헤더 온리 라이브러리 설정
set(SPDLOG_INCLUDE_DIR ${THIRD_PARTY_DIR}/spdlog/include)

# 서브 프로젝트 추가
add_subdirectory(Common)
add_subdirectory(NetworkLib)
add_subdirectory(GameServer)
add_subdirectory(ClientTestTool)

# 빌드 정보 출력
message(STATUS "===========================================")
message(STATUS "Game Server Project Configuration")
message(STATUS "===========================================")
message(STATUS "Build Type: ${CMAKE_BUILD_TYPE}")
message(STATUS "C++ Standard: ${CMAKE_CXX_STANDARD}")
message(STATUS "Compiler: ${CMAKE_CXX_COMPILER_ID} ${CMAKE_CXX_COMPILER_VERSION}")
message(STATUS "")
message(STATUS "ThirdParty Libraries:")
message(STATUS "  ASIO: ${ASIO_INCLUDE_DIR}")
message(STATUS "  JSON: ${JSON_INCLUDE_DIR}")
message(STATUS "  spdlog: ${SPDLOG_INCLUDE_DIR}")
message(STATUS "===========================================")

