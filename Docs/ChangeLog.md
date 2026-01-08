# 변경 로그

모든 주요 변경사항은 이 파일에 기록됩니다.

형식은 [Keep a Changelog](https://keepachangelog.com/ko/1.0.0/)를 따르며,
이 프로젝트는 [Semantic Versioning](https://semver.org/lang/ko/)을 준수합니다.

## [Unreleased]

### 계획된 기능
- Common 모듈 구현 (패킷 구조, 로깅)
- NetworkLib 기본 TCP 서버 구현
- ClientTestTool 기본 버전
- GameServer Echo 서버
- 데이터베이스 연동

## [0.1.0] - 2026-01-07

### Added
- 초기 프로젝트 구조 생성
- 폴더 구조: NetworkLib, GameServer, ClientTestTool, Common, Docs, ThirdParty
- CMake 빌드 시스템 설정
- 프로젝트 문서 작성
  - README.md: 프로젝트 개요 및 빌드 가이드
  - Architecture.md: 시스템 아키텍처 설계
  - NetworkProtocol.md: 네트워크 프로토콜 명세
  - DevelopmentGuide.md: 개발 가이드 및 코딩 컨벤션
  - TestingGuide.md: 테스트 가이드
- .gitignore 파일 생성
- 헤더 온리 라이브러리 사용 결정 (ASIO, nlohmann-json, spdlog)

### 다음 단계
1. Git 서브모듈로 외부 라이브러리 추가
2. Common 모듈 기본 구현
3. NetworkLib 기본 구현
4. 간단한 Echo 서버 구현

---

## 버전 규칙

- **Major (X.0.0)**: 하위 호환성이 없는 변경
- **Minor (0.X.0)**: 하위 호환성 있는 기능 추가
- **Patch (0.0.X)**: 하위 호환성 있는 버그 수정

## 변경 타입

- **Added**: 새로운 기능
- **Changed**: 기존 기능 변경
- **Deprecated**: 곧 제거될 기능
- **Removed**: 제거된 기능
- **Fixed**: 버그 수정
- **Security**: 보안 관련 수정
