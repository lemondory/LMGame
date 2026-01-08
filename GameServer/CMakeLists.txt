cmake_minimum_required(VERSION 3.15)
project(GameServer VERSION 1.0.0 LANGUAGES CXX)

# 소스 파일
set(GAMESERVER_SOURCES
    src/main.cpp
    src/ZoneThread.cpp
    src/ZoneManager.cpp
    # src/GameSession.cpp
    # src/Player.cpp
    # src/Room.cpp
    # src/GameLogic.cpp
    # src/PacketProcessor.cpp
    # src/DatabaseManager.cpp
)

# 헤더 파일
set(GAMESERVER_HEADERS
    include/GameServer/ZoneTypes.h
    include/GameServer/ZoneThread.h
    include/GameServer/ZoneManager.h
    include/GameServer/PlayerInfo.h
    include/GameServer/PacketCallback.h
    # include/GameServer/GameSession.h
    # include/GameServer/Player.h
    # include/GameServer/Room.h
    # include/GameServer/GameLogic.h
    # include/GameServer/PacketProcessor.h
    # include/GameServer/DatabaseManager.h
)

# 실행 파일 생성
add_executable(GameServer ${GAMESERVER_SOURCES})

# 인클루드 디렉터리
target_include_directories(GameServer PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/NetworkLib/include
)

# 라이브러리 링크
target_link_libraries(GameServer PRIVATE
    Common
    NetworkLib
)

# 설정 파일 복사
file(COPY ${CMAKE_CURRENT_SOURCE_DIR}/config
     DESTINATION ${CMAKE_CURRENT_BINARY_DIR})

message(STATUS "GameServer configured (not built yet)")
