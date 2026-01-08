# 아키텍처 설계

## 개요

이 문서는 C++ 게임 서버 프로젝트의 전체 아키텍처를 설명합니다.

## 시스템 아키텍처

```
┌─────────────────────────────────────────────────────────┐
│                   Client Application                     │
└─────────────────────┬───────────────────────────────────┘
                      │ TCP/IP
                      ▼
┌─────────────────────────────────────────────────────────┐
│                    Game Server                           │
│  ┌───────────────────────────────────────────────────┐  │
│  │          GameSession (세션 관리)                   │  │
│  └───────────────┬───────────────────────────────────┘  │
│                  │                                       │
│  ┌───────────────▼───────────────┬──────────────────┐   │
│  │   PacketProcessor          │  GameLogic        │   │
│  │   (패킷 처리)              │  (게임 로직)      │   │
│  └───────────────┬───────────────┴──────────────────┘   │
│                  │                                       │
│  ┌───────────────▼───────────────────────────────────┐  │
│  │           NetworkLib (네트워크 레이어)             │  │
│  │   - TcpServer (ASIO 기반)                         │  │
│  │   - Session Management                            │  │
│  │   - Packet Handler                                │  │
│  └───────────────────────────────────────────────────┘  │
└─────────────────────────────────────────────────────────┘
                      │
                      ▼
         ┌────────────────────────┐
         │  Database (Optional)   │
         │  - MySQL / PostgreSQL  │
         │  - Redis (Caching)     │
         └────────────────────────┘
```

## 모듈 구조

### 1. Common (공통 모듈)

**역할**: 서버와 클라이언트가 공유하는 기본 구조와 유틸리티

**주요 컴포넌트**:
- `Packet.h/cpp`: 패킷 구조체 정의
- `PacketId.h`: 패킷 ID 열거형
- `Logger.h/cpp`: 로깅 시스템 (spdlog 래퍼)
- `Serialization.h`: 직렬화/역직렬화 헬퍼
- `Timer.h/cpp`: 타이머 유틸리티

**의존성**: spdlog, nlohmann-json

### 2. NetworkLib (네트워크 라이브러리)

**역할**: 재사용 가능한 비동기 네트워크 레이어

**주요 컴포넌트**:
- `TcpServer`: ASIO 기반 TCP 서버
  - 클라이언트 연결 수락
  - 비동기 I/O 처리
  - 스레드 풀 관리
- `Session`: 클라이언트 세션 관리
  - 연결 상태 관리
  - 송수신 버퍼 관리
  - 타임아웃 처리
- `PacketHandler`: 패킷 핸들러 인터페이스
  - 패킷 파싱
  - 패킷 디스패칭
- `Buffer`: 순환 버퍼 구현
  - 효율적인 메모리 관리
  - 부분 패킷 처리

**의존성**: ASIO, Common

### 3. GameServer (게임 서버)

**역할**: 실제 게임 로직을 처리하는 서버 애플리케이션

**주요 컴포넌트**:
- `main.cpp`: 서버 진입점
  - 설정 로드
  - 서버 초기화
  - 시그널 핸들링
- `GameSession`: NetworkLib의 Session 확장
  - 플레이어 정보 연결
  - 인증 상태 관리
- `Player`: 플레이어 엔티티
  - 플레이어 데이터
  - 상태 관리
- `Room`: 게임 룸/채널
  - 플레이어 그룹 관리
  - 브로드캐스팅
- `GameLogic`: 게임 로직 매니저
  - 게임 규칙 처리
  - 상태 업데이트
  - 이벤트 처리
- `PacketProcessor`: 게임 패킷 처리
  - 패킷 라우팅
  - 비즈니스 로직 호출
- `DatabaseManager`: DB 연동 (선택적)
  - 커넥션 풀 관리
  - 쿼리 실행

**의존성**: NetworkLib, Common

### 4. ClientTestTool (테스트 도구)

**역할**: 서버 테스트를 위한 클라이언트 시뮬레이터

**주요 컴포넌트**:
- `TestClient`: 테스트 클라이언트
  - 서버 연결
  - 패킷 송수신
  - 로그 수집
- `AutoTester`: 자동화 테스트
  - 스크립트 파싱
  - 시나리오 실행
  - 결과 검증
- `CommandInterface`: 대화형 인터페이스
  - 명령어 입력
  - 수동 패킷 전송
  - 상태 모니터링

**의존성**: NetworkLib, Common

## 데이터 플로우

### 클라이언트 연결 플로우

```
1. Client -> Connect -> TcpServer
2. TcpServer -> Create Session -> GameSession
3. GameSession -> Send Welcome Packet -> Client
4. Client -> Send Login Request -> GameSession
5. GameSession -> Validate -> PacketProcessor
6. PacketProcessor -> Create Player -> GameLogic
7. GameLogic -> Join Room -> Room
8. Room -> Broadcast Player Join -> All Clients
```

### 패킷 처리 플로우

```
1. Client sends packet data
2. Session receives data into receive buffer
3. Buffer parses packet header (size, id)
4. PacketHandler dispatches to appropriate handler
5. PacketProcessor processes game logic
6. GameLogic updates game state
7. Response packet created
8. Session sends packet to client(s)
```

## 스레드 모델

### ASIO 스레드 풀

```
Main Thread:
  - 서버 초기화
  - 설정 로드
  - 시그널 핸들링

I/O Thread Pool (N threads):
  - 네트워크 I/O 처리
  - 패킷 수신/발송
  - 타이머 콜백

Game Logic Thread:
  - 게임 상태 업데이트
  - 주기적인 틱 처리
  - 방송 메시지 처리
```

### 동기화 전략

- **Lock-free 큐**: 스레드 간 메시지 전달
- **Strand**: ASIO의 strand를 사용한 순서 보장
- **Mutex**: 공유 데이터 보호 (최소화)

## 설정 관리

### server_config.json

```json
{
  "server": {
    "port": 8080,
    "max_connections": 1000,
    "io_threads": 4
  },
  "game": {
    "tick_rate": 20,
    "max_rooms": 100,
    "max_players_per_room": 50
  },
  "logging": {
    "level": "info",
    "file": "server.log",
    "console": true
  }
}
```

## 확장 가능성

### 수평 확장 (Horizontal Scaling)

- **로드 밸런서**: 여러 게임 서버 인스턴스 운영
- **Redis**: 세션 공유 및 캐싱
- **메시지 큐**: 서버 간 통신

### 수직 확장 (Vertical Scaling)

- **스레드 풀 조정**: I/O 스레드 수 증가
- **메모리 풀**: 자주 할당되는 객체 풀링
- **비동기 DB**: DB 쿼리 비동기 처리

## 보안 고려사항

1. **DDoS 방어**
   - 연결 수 제한
   - Rate limiting
   - IP 블랙리스트

2. **데이터 검증**
   - 패킷 크기 검증
   - 입력 값 범위 검증
   - SQL Injection 방어

3. **암호화** (선택적)
   - TLS/SSL 지원
   - 패스워드 해싱 (bcrypt)

## 성능 최적화

1. **Zero-copy**: 불필요한 메모리 복사 최소화
2. **Object pooling**: 빈번한 할당/해제 객체 풀링
3. **Compile-time 최적화**: 템플릿 및 constexpr 활용
4. **프로파일링**: 병목 지점 식별 및 개선

## 다음 단계

1. Phase 1: Common + NetworkLib 기본 구현
2. Phase 2: Echo 서버 구현
3. Phase 3: 게임 로직 추가
4. Phase 4: 데이터베이스 연동
5. Phase 5: 최적화 및 부하 테스트
