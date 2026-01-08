# ThirdParty 라이브러리 설치 가이드

## 개요

이 프로젝트는 **헤더 온리 라이브러리**를 사용하여 별도의 빌드나 컴파일 없이 바로 사용할 수 있습니다.
Git 서브모듈을 사용하여 라이브러리를 관리하므로 다른 PC에서도 동일한 환경을 쉽게 구축할 수 있습니다.

## 필요한 라이브러리

| 라이브러리 | 버전 | 용도 | 저장소 |
|-----------|------|------|--------|
| ASIO | 1.28+ | 비동기 네트워크 I/O | https://github.com/chriskohlhoff/asio |
| nlohmann-json | 3.11+ | JSON 파싱/직렬화 | https://github.com/nlohmann/json |
| spdlog | 1.12+ | 고성능 로깅 | https://github.com/gabime/spdlog |

## 설치 방법

### 방법 1: 자동 설치 스크립트 (권장)

프로젝트 루트에서 다음 명령어를 실행합니다:

```powershell
# PowerShell
.\setup_thirdparty.ps1
```

또는 수동으로 명령어 실행:

```powershell
# ASIO 추가
git submodule add https://github.com/chriskohlhoff/asio.git ThirdParty/asio
git submodule update --init --recursive

# nlohmann-json 추가
git submodule add https://github.com/nlohmann/json.git ThirdParty/json
git submodule update --init --recursive

# spdlog 추가
git submodule add https://github.com/gabime/spdlog.git ThirdParty/spdlog
git submodule update --init --recursive
```

### 방법 2: 기존 저장소 클론 시

이미 서브모듈이 설정된 저장소를 클론하는 경우:

```powershell
# 저장소 클론과 동시에 서브모듈 초기화
git clone --recurse-submodules <repository-url>
```

또는 이미 클론한 경우:

```powershell
# 서브모듈 초기화 및 업데이트
git submodule update --init --recursive
```

## 설치 확인

ThirdParty 폴더 구조가 다음과 같아야 합니다:

```
ThirdParty/
├── asio/
│   └── asio/
│       └── include/
│           └── asio.hpp
├── json/
│   └── include/
│       └── nlohmann/
│           └── json.hpp
└── spdlog/
    └── include/
        └── spdlog/
            └── spdlog.h
```

### 확인 명령어

```powershell
# ASIO 확인
Test-Path ThirdParty/asio/asio/include/asio.hpp

# nlohmann-json 확인
Test-Path ThirdParty/json/include/nlohmann/json.hpp

# spdlog 확인
Test-Path ThirdParty/spdlog/include/spdlog/spdlog.h
```

모두 `True`를 반환하면 정상적으로 설치된 것입니다.

## 서브모듈 업데이트

라이브러리를 최신 버전으로 업데이트하려면:

```powershell
# 모든 서브모듈 업데이트
git submodule update --remote

# 특정 서브모듈만 업데이트
git submodule update --remote ThirdParty/asio
```

## 버전 고정

특정 버전을 사용하려면:

```powershell
# 특정 커밋/태그로 체크아웃
cd ThirdParty/asio
git checkout asio-1-28-0
cd ../..

# 변경사항 커밋
git add ThirdParty/asio
git commit -m "Pin ASIO to version 1.28.0"
```

## CMake 설정

CMakeLists.txt에서 ThirdParty 라이브러리 경로가 올바르게 설정되어 있는지 확인:

```cmake
# ThirdParty 라이브러리 인클루드 경로 설정
set(THIRD_PARTY_DIR ${CMAKE_SOURCE_DIR}/ThirdParty)

# ASIO
set(ASIO_INCLUDE_DIR ${THIRD_PARTY_DIR}/asio/asio/include)

# nlohmann-json
set(JSON_INCLUDE_DIR ${THIRD_PARTY_DIR}/json/include)

# spdlog
set(SPDLOG_INCLUDE_DIR ${THIRD_PARTY_DIR}/spdlog/include)
```

## 문제 해결

### "서브모듈이 비어있음"

**증상**: ThirdParty 폴더에 빈 디렉터리만 존재

**해결**:
```powershell
git submodule update --init --recursive
```

### "헤더 파일을 찾을 수 없음"

**증상**: 빌드 시 `asio.hpp` 또는 `json.hpp`를 찾을 수 없다는 에러

**원인**: 서브모듈이 초기화되지 않았거나 경로가 잘못됨

**해결**:
1. 서브모듈 상태 확인:
   ```powershell
   git submodule status
   ```
2. 앞에 `-`가 있으면 초기화되지 않은 것:
   ```powershell
   git submodule update --init --recursive
   ```

### "권한 거부" 에러

**증상**: Git 서브모듈 추가 시 권한 에러

**해결**: HTTPS 대신 SSH 사용 또는 Git 인증 설정 확인

### CMake에서 경로를 찾지 못함

**증상**: CMake 설정 시 라이브러리 경로 에러

**해결**:
1. ThirdParty 폴더 구조 확인
2. CMakeLists.txt의 경로 변수 확인
3. Build 폴더 삭제 후 재생성:
   ```powershell
   Remove-Item -Recurse -Force Build
   cmake -S . -B Build
   ```

## 수동 설치 (서브모듈 미사용)

Git 서브모듈을 사용하지 않으려면:

### ASIO

1. https://github.com/chriskohlhoff/asio/releases 에서 다운로드
2. `ThirdParty/asio`에 압축 해제

### nlohmann-json

1. https://github.com/nlohmann/json/releases 에서 `json.hpp` 다운로드
2. `ThirdParty/json/include/nlohmann/json.hpp`로 저장

### spdlog

1. https://github.com/gabime/spdlog/releases 에서 다운로드
2. `ThirdParty/spdlog`에 압축 해제

## 대안: vcpkg 사용 (선택적)

vcpkg를 사용하고 싶다면:

### vcpkg 설치

```powershell
git clone https://github.com/Microsoft/vcpkg.git C:\dev\vcpkg
cd C:\dev\vcpkg
.\bootstrap-vcpkg.bat
```

### 라이브러리 설치

```powershell
.\vcpkg install asio:x64-windows
.\vcpkg install nlohmann-json:x64-windows
.\vcpkg install spdlog:x64-windows
```

### CMake 설정

```powershell
cmake -S . -B Build -DCMAKE_TOOLCHAIN_FILE=C:/dev/vcpkg/scripts/buildsystems/vcpkg.cmake
```

**단점**: 다른 PC에서도 vcpkg 설치 및 라이브러리 설치 필요

**Git 서브모듈 방식의 장점**: 
- 저장소 클론만으로 모든 의존성 포함
- 버전 관리 용이
- 다른 PC에서 동일한 환경 보장

## 추천 방식

**Git 서브모듈 사용을 강력히 권장**합니다:
- ✅ 간단한 설정 (`git submodule update --init --recursive`)
- ✅ 버전 일관성 보장
- ✅ 팀 협업 용이
- ✅ 다른 PC에서 즉시 빌드 가능

## 다음 단계

1. 서브모듈 설치 확인
2. CMake 빌드 테스트:
   ```powershell
   cmake -S . -B Build
   ```
3. 빌드 성공 확인
4. 첫 번째 프로그램 작성 시작
