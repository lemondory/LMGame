# 개발 가이드

## 개발 환경 설정

### 필수 도구

- **C++ 컴파일러**: 
  - Windows: Visual Studio 2019 이상 (MSVC)
  - Linux: GCC 9+ 또는 Clang 10+
- **CMake**: 3.15 이상
- **Git**: 버전 관리 및 서브모듈

### 1. 저장소 클론

```powershell
git clone <repository-url>
cd Server
```

### 2. 외부 라이브러리 설치 (Git Submodule)

프로젝트는 헤더 온리 라이브러리를 사용하여 별도의 빌드나 설치가 필요 없습니다.

```powershell
# ASIO
git submodule add https://github.com/chriskohlhoff/asio.git ThirdParty/asio

# nlohmann-json
git submodule add https://github.com/nlohmann/json.git ThirdParty/json

# spdlog
git submodule add https://github.com/gabime/spdlog.git ThirdParty/spdlog

# 서브모듈 초기화
git submodule update --init --recursive
```

### 3. Visual Studio에서 프로젝트 열기

```powershell
# CMake 프로젝트로 열기
# Visual Studio > File > Open > CMake > CMakeLists.txt 선택
```

또는 솔루션 파일 생성:

```powershell
cmake -S . -B Build -G "Visual Studio 16 2019" -A x64
# Build/GameServerProject.sln 파일을 Visual Studio로 열기
```

### 4. 빌드

```powershell
cmake --build Build --config Debug
```

또는 Visual Studio에서 `Ctrl+Shift+B` (빌드)

## 코딩 컨벤션

### 네이밍 규칙

- **클래스/구조체**: PascalCase
  ```cpp
  class TcpServer { };
  struct PacketHeader { };
  ```

- **함수/메서드**: PascalCase
  ```cpp
  void StartServer();
  bool IsConnected() const;
  ```

- **변수**: camelCase
  ```cpp
  int playerCount = 0;
  std::string userName;
  ```

- **멤버 변수**: camelCase + _ 접두사
  ```cpp
  class Player {
  private:
      int _playerId;
      std::string _playerName;
  };
  ```

- **상수**: UPPER_SNAKE_CASE
  ```cpp
  constexpr int MAX_PLAYERS = 100;
  const char* SERVER_VERSION = "1.0.0";
  ```

- **네임스페이스**: lowercase
  ```cpp
  namespace network { }
  namespace game { }
  ```

### 파일 구조

- **헤더 파일**: `.h` 확장자
- **구현 파일**: `.cpp` 확장자
- **헤더 가드**: `#pragma once` 사용

```cpp
// Session.h
#pragma once

#include <memory>
#include <string>

namespace network {

class Session {
public:
    Session();
    ~Session();
    
    void Start();
    void Stop();
    
private:
    int _sessionId;
};

} // namespace network
```

### 인클루드 순서

```cpp
// 1. 현재 파일의 헤더 (구현 파일인 경우)
#include "Session.h"

// 2. C++ 표준 라이브러리
#include <iostream>
#include <vector>
#include <memory>

// 3. 외부 라이브러리
#include <asio.hpp>
#include <nlohmann/json.hpp>
#include <spdlog/spdlog.h>

// 4. 프로젝트 헤더
#include "Common/Logger.h"
#include "Common/Packet.h"
```

### 주석

- **클래스/함수**: 간결한 설명 추가
  ```cpp
  /// TCP 서버 클래스
  /// 클라이언트 연결을 수락하고 세션을 관리합니다
  class TcpServer {
      /// 서버를 시작합니다
      /// @param port 리스닝 포트 번호
      /// @return 성공 시 true
      bool Start(uint16_t port);
  };
  ```

- **복잡한 로직**: 설명 추가
  ```cpp
  // 부분 패킷 처리: 버퍼에 완전한 패킷이 있는지 확인
  while (_buffer.Size() >= sizeof(PacketHeader)) {
      // ...
  }
  ```

### 스마트 포인터 사용

- **소유권**: `std::unique_ptr` 사용
- **공유**: `std::shared_ptr` 사용
- **약한 참조**: `std::weak_ptr` 사용
- **Raw 포인터**: 피하기 (비소유 참조만 허용)

```cpp
// Good
std::unique_ptr<Session> session = std::make_unique<Session>();
std::shared_ptr<Player> player = std::make_shared<Player>();

// Bad
Session* session = new Session();  // 피하기!
```

### 에러 처리

- **예외**: 생성자, 리소스 할당 실패
- **리턴 값**: 일반적인 에러 (bool, std::optional)

```cpp
// 예외 사용
TcpServer::TcpServer(uint16_t port) {
    if (port == 0) {
        throw std::invalid_argument("Invalid port number");
    }
}

// 리턴 값 사용
std::optional<Player> FindPlayer(int playerId) {
    auto it = _players.find(playerId);
    if (it != _players.end()) {
        return it->second;
    }
    return std::nullopt;
}
```

## Git 워크플로우

### 브랜치 전략

- `main`: 안정적인 릴리스 버전
- `develop`: 개발 중인 코드
- `feature/*`: 새로운 기능
- `bugfix/*`: 버그 수정
- `hotfix/*`: 긴급 수정

### 커밋 메시지

```
<type>: <subject>

<body>

<footer>
```

**Type**:
- `feat`: 새로운 기능
- `fix`: 버그 수정
- `docs`: 문서 변경
- `style`: 코드 포맷팅
- `refactor`: 리팩토링
- `test`: 테스트 추가
- `chore`: 빌드 설정 등

**예시**:
```
feat: Add player authentication

- Implement login/logout packet handlers
- Add session token validation
- Update protocol documentation

Closes #123
```

## 디버깅

### Visual Studio 디버거

1. 중단점 설정: `F9`
2. 디버그 시작: `F5`
3. 단계별 실행: `F10` (Step Over), `F11` (Step Into)
4. 변수 조사: Watch, Locals, Autos 창 활용

### 로깅

프로젝트는 spdlog를 사용합니다:

```cpp
#include "Common/Logger.h"

// 로그 레벨
Logger::Debug("Debug message: {}", value);
Logger::Info("Server started on port {}", port);
Logger::Warn("Connection timeout for session {}", sessionId);
Logger::Error("Failed to parse packet: {}", error);
Logger::Critical("Fatal error: {}", error);
```

### 메모리 누수 검사

Windows:
- Visual Studio의 CRT 메모리 누수 검사
- `_CrtDumpMemoryLeaks()` 사용

Linux:
- Valgrind 사용
  ```bash
  valgrind --leak-check=full ./GameServer
  ```

## 테스트

### 단위 테스트 (Google Test)

```cpp
#include <gtest/gtest.h>
#include "NetworkLib/Buffer.h"

TEST(BufferTest, WriteAndRead) {
    Buffer buffer;
    buffer.Write("Hello", 5);
    
    char data[5];
    buffer.Read(data, 5);
    
    EXPECT_EQ(memcmp(data, "Hello", 5), 0);
}
```

### ClientTestTool 사용

```powershell
cd Build\ClientTestTool\Release
.\ClientTestTool.exe

# 대화형 모드
> connect localhost 8080
Connected!
> login player1 password123
Login successful
> send_chat "Hello, World!"
Message sent
```

## 성능 프로파일링

### Visual Studio Profiler

1. Debug > Performance Profiler
2. CPU Usage 선택
3. Start 클릭
4. 서버 실행 및 부하 테스트
5. Stop Collection
6. 결과 분석 (Hot Path, Call Tree)

### 수동 타이밍

```cpp
#include <chrono>

auto start = std::chrono::high_resolution_clock::now();

// 측정할 코드
ProcessPacket(packet);

auto end = std::chrono::high_resolution_clock::now();
auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
Logger::Debug("ProcessPacket took {} μs", duration.count());
```

## 빌드 설정

### Debug vs Release

- **Debug**: 디버깅 심볼, 최적화 없음, 로그 상세
- **Release**: 최적화 활성화, 로그 최소화

```powershell
# Debug 빌드
cmake -S . -B Build -DCMAKE_BUILD_TYPE=Debug
cmake --build Build --config Debug

# Release 빌드
cmake -S . -B Build -DCMAKE_BUILD_TYPE=Release
cmake --build Build --config Release
```

### 빌드 옵션

CMakeLists.txt에서 옵션 추가 가능:

```cmake
option(ENABLE_TESTS "Build tests" ON)
option(ENABLE_LOGGING "Enable detailed logging" ON)
```

## 문제 해결

### 빌드 에러

**"asio.hpp not found"**
- 서브모듈이 초기화되지 않음
- 해결: `git submodule update --init --recursive`

**링커 에러**
- CMake 캐시 문제
- 해결: Build 폴더 삭제 후 재빌드

### 런타임 에러

**"Address already in use"**
- 포트가 이미 사용 중
- 해결: 다른 포트 사용 또는 기존 프로세스 종료

**"Connection refused"**
- 서버가 실행되지 않음
- 해결: 서버 먼저 실행

## 참고 자료

- [ASIO Documentation](https://think-async.com/Asio/asio-1.18.1/doc/)
- [nlohmann-json](https://github.com/nlohmann/json)
- [spdlog](https://github.com/gabime/spdlog)
- [C++ Core Guidelines](https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines)
