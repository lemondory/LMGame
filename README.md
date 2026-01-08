# C++ Game Server Project

현대적인 C++ 기반의 확장 가능한 게임 서버 프로젝트입니다.

## 프로젝트 구조

```
Server/
├── NetworkLib/          # 재사용 가능한 네트워크 라이브러리
├── GameServer/          # 게임 서버 메인 애플리케이션
├── ClientTestTool/      # 클라이언트 테스트 도구
├── Common/              # 공통 유틸리티 및 프로토콜
├── Docs/                # 프로젝트 문서
└── ThirdParty/          # 외부 라이브러리 (헤더 온리)
```

## 주요 특징

- **헤더 온리 라이브러리 사용**: 별도의 패키지 관리자 없이 git clone만으로 빌드 가능
- **모듈화된 설계**: 네트워크 레이어와 게임 로직 분리
- **테스트 도구 포함**: 자동화된 테스트 및 부하 테스트 지원
- **CMake 기반 빌드**: 크로스 플랫폼 지원

## 필요한 도구

- **C++ 컴파일러**: MSVC 2019+, GCC 9+, 또는 Clang 10+
- **CMake**: 3.15 이상
- **Git**: 서브모듈 관리용

## 빌드 방법

### 1. 저장소 클론 및 서브모듈 초기화

```powershell
git clone <repository-url>
cd Server
git submodule update --init --recursive
```

### 2. 빌드 디렉터리 생성 및 CMake 실행

```powershell
cmake -S . -B Build -DCMAKE_BUILD_TYPE=Release
```

Visual Studio를 사용하는 경우:
```powershell
cmake -S . -B Build -G "Visual Studio 16 2019" -A x64
```

### 3. 빌드

```powershell
cmake --build Build --config Release
```

## 실행 방법

### 게임 서버 실행

```powershell
cd Build\GameServer\Release
.\GameServer.exe
```

### 클라이언트 테스트 도구 실행

```powershell
cd Build\ClientTestTool\Release
.\ClientTestTool.exe
```

## 사용 라이브러리

프로젝트는 다음 헤더 온리 라이브러리를 사용합니다 (ThirdParty 폴더에 포함):

- **ASIO** (standalone): 비동기 네트워크 I/O
- **nlohmann-json**: JSON 파싱 및 직렬화
- **spdlog**: 고성능 로깅

## 문서

자세한 문서는 `Docs/` 폴더를 참조하세요:

- [아키텍처 설계](Docs/Architecture.md)
- [네트워크 프로토콜](Docs/NetworkProtocol.md)
- [개발 가이드](Docs/DevelopmentGuide.md)
- [테스트 가이드](Docs/TestingGuide.md)

## 개발 시작하기

1. **설정 확인**: `GameServer/config/server_config.json` 파일에서 서버 설정 확인
2. **문서 읽기**: `Docs/DevelopmentGuide.md`에서 코딩 컨벤션 및 워크플로우 확인
3. **테스트 실행**: ClientTestTool로 기본 접속 테스트

## 라이선스

MIT License

## 기여

버그 리포트 및 기능 제안은 Issues를 통해 제출해주세요.
