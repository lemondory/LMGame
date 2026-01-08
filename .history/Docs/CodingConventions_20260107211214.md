# C++ 프로젝트 구조 및 네이밍 컨벤션

## 폴더 구조 설계

### include 폴더의 중복 구조 이유

```
Common/
  include/
    Common/      ← 왜 중복되는가?
      Packet.h
      Logger.h
```

**이유 1: Include 경로 충돌 방지**

헤더를 include할 때:
```cpp
#include "Common/Packet.h"   // ✅ 명확함
#include "Packet.h"          // ❌ 어느 모듈의 Packet인지 모호
```

**이유 2: 모듈 구분**

다른 모듈과 동일한 이름의 헤더가 있을 수 있음:
```cpp
#include "Common/Logger.h"    // Common 모듈의 Logger
#include "Network/Logger.h"   // Network 모듈의 Logger (가상)
```

**이유 3: C++ 표준 관례**

대부분의 C++ 라이브러리가 이 패턴을 사용:
```cpp
#include <nlohmann/json.hpp>  // ThirdParty/json/include/nlohmann/json.hpp
#include <spdlog/spdlog.h>    // ThirdParty/spdlog/include/spdlog/spdlog.h
```

### 실제 파일 경로 vs Include 경로

| 실제 파일 경로 | Include 문 | CMake 설정 |
|---------------|-----------|-----------|
| `Common/include/Common/Packet.h` | `#include "Common/Packet.h"` | `target_include_directories(... Common/include)` |
| `NetworkLib/include/NetworkLib/Session.h` | `#include "NetworkLib/Session.h"` | `target_include_directories(... NetworkLib/include)` |

CMake에서 `include` 디렉터리를 지정하므로, `#include`는 그 아래부터 경로를 작성합니다.

## 대소문자 규칙

### C++ 폴더명 - 대문자 사용 이유

**권장**: PascalCase (각 단어 첫 글자 대문자)

```
✅ CommonLib/
✅ NetworkLib/
✅ GameServer/

❌ commonlib/
❌ network_lib/
❌ game-server/
```

**이유**:
1. **가독성**: 모듈 이름이 명확하게 구분됨
2. **C++ 관례**: STL, Boost 등 대부분의 C++ 프로젝트가 이 방식 사용
3. **클래스명과 일치**: 폴더명이 주로 클래스/모듈명과 매칭

### 파일명 규칙

| 항목 | 규칙 | 예시 |
|------|------|------|
| **헤더 파일** | PascalCase + `.h` | `Session.h`, `PacketHandler.h` |
| **구현 파일** | PascalCase + `.cpp` | `Session.cpp`, `PacketHandler.cpp` |
| **main 파일** | lowercase | `main.cpp` |

## 크로스 플랫폼 고려사항 (Windows ↔ Mac)

### 파일 시스템 차이

| 특성 | Windows | Mac/Linux |
|------|---------|-----------|
| **대소문자 구분** | 구분 안 함 | 구분함 |
| **경로 구분자** | `\` 또는 `/` | `/` |

### 주의사항

**문제 상황**:
```cpp
// Windows에서 작동
#include "Common/packet.h"   // Common/Packet.h와 동일하게 인식

// Mac에서 에러
#include "Common/packet.h"   // Common/Packet.h를 찾을 수 없음
```

**해결책**:
```cpp
// ✅ 항상 정확한 대소문자 사용
#include "Common/Packet.h"

// ✅ CMake는 슬래시 사용
target_include_directories(Common PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)
```

## Namespace 관리

### 기본 원칙

네임스페이스는 **모듈 계층 구조**를 반영해야 합니다.

### 옵션 1: 단순 구조 (현재 방식)

```cpp
namespace common {
    class Packet { };
    class Logger { };
}

namespace network {
    class Session { };
    class TcpServer { };
}

namespace game {
    class Player { };
    class Room { };
}
```

**장점**: 간단하고 직관적
**단점**: 이름 충돌 가능성 (다른 프로젝트와)

### 옵션 2: 프로젝트 네임스페이스 추가 (추천)

```cpp
namespace lemondory {
    namespace common {
        class Packet { };
    }
    
    namespace network {
        class Session { };
    }
    
    namespace game {
        class Player { };
    }
}

// 사용
lemondory::common::Packet packet;
lemondory::network::Session session;
```

**장점**: 
- 전역 네임스페이스 오염 방지
- 프로젝트 식별 명확
- 라이브러리로 배포 시 충돌 없음

**단점**: 코드가 약간 길어짐

### 옵션 3: 짧은 약어 사용

```cpp
namespace lm {  // lemondory
    namespace common { }
    namespace network { }
    namespace game { }
}

// 사용
lm::common::Packet packet;
```

**장점**: 타이핑 편리
**단점**: 약어의 의미가 불명확할 수 있음

### 옵션 4: 중첩 네임스페이스 (C++17)

```cpp
// C++17부터 지원
namespace lemondory::common {
    class Packet { };
}

namespace lemondory::network {
    class Session { };
}
```

**장점**: 가독성 좋고 간결
**요구사항**: C++17 이상

## 네이밍 추천

프로젝트별 특성을 고려한 추천:

### 추천 1: 개인/소규모 프로젝트

```cpp
namespace gwangmo {
    namespace common { }
    namespace network { }
    namespace game { }
}
```

- 개인 프로젝트임을 명확히 표시
- 포트폴리오용으로 좋음

### 추천 2: 프로젝트 이름 기반

```cpp
namespace gameserver {  또는 gamesrv
    namespace common { }
    namespace network { }
    namespace game { }
}
```

- 프로젝트 목적이 명확
- 여러 프로젝트를 운영 시 구분 용이

### 추천 3: 짧은 약어 (가장 실용적) ⭐

```cpp
namespace gs {  // game server
    namespace common { }
    namespace net { }      // network도 줄임
    namespace game { }
}

// 사용 예
gs::common::Packet packet;
gs::net::Session session;
gs::game::Player player;
```

**이 방식을 추천하는 이유**:
- ✅ 타이핑 편리
- ✅ 가독성 유지
- ✅ 프로젝트 식별 가능
- ✅ 확장성 좋음

## 실전 적용 예시

### 현재 구조 개선안

```cpp
// Common/include/Common/PacketId.h
#pragma once

namespace gs::common {  // gameserver::common

enum class PacketId : uint16_t {
    LOGIN_REQUEST = 1000,
    // ...
};

} // namespace gs::common
```

```cpp
// NetworkLib/include/NetworkLib/Session.h
#pragma once

namespace gs::net {  // gameserver::network

class Session {
    // ...
};

} // namespace gs::net
```

```cpp
// GameServer/src/main.cpp
#include "Common/Logger.h"
#include "NetworkLib/Session.h"

int main() {
    gs::common::Logger::Initialize();
    gs::net::Session session;
    // ...
}
```

### using 선언으로 편의성 높이기

```cpp
// 파일 전체에서 사용
using namespace gs::common;

Logger::Info("Hello");
Packet packet;

// 또는 특정 타입만
using gs::common::Packet;
using gs::common::Logger;
```

## 권장 사항 요약

### 폴더 구조
✅ `ModuleName/include/ModuleName/Header.h` 패턴 유지
✅ PascalCase 사용 (Windows ↔ Mac 호환)
✅ 정확한 대소문자 사용 필수

### Namespace
✅ **최종 추천**: `gs::모듈명` (gs = game server)
```cpp
namespace gs::common { }
namespace gs::net { }
namespace gs::game { }
```

**대안**:
- 개인 프로젝트 강조: `gwangmo::common`
- 더 짧게: `lm::common` (lemondory)

### 선택 기준

| 네이밍 | 추천 상황 |
|--------|----------|
| `gs::*` | 실용성 중시, 프로젝트 중심 |
| `gwangmo::*` | 포트폴리오, 개인 브랜딩 |
| `lm::*` | 개인 + 간결함 |
| `common` (최상위) | 소규모, 학습용 |

**개인적 추천**: `gs::common`, `gs::net`, `gs::game` - 가장 실용적이고 확장 가능합니다.
