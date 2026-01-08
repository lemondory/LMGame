# 네트워크 프로토콜 명세

## 패킷 구조

모든 패킷은 다음과 같은 공통 헤더를 가집니다:

```
┌──────────────┬──────────────┬──────────────┐
│  Packet Size │  Packet ID   │   Payload    │
│   (2 bytes)  │  (2 bytes)   │  (variable)  │
└──────────────┴──────────────┴──────────────┘
```

### 헤더 필드

- **Packet Size** (uint16_t): 헤더를 포함한 전체 패킷 크기 (최소 4, 최대 65535)
- **Packet ID** (uint16_t): 패킷 종류를 식별하는 ID
- **Payload**: 패킷 데이터 (JSON 형식)

## 패킷 ID 정의

### 클라이언트 → 서버

| ID | 이름 | 설명 |
|----|------|------|
| 1000 | LOGIN_REQUEST | 로그인 요청 |
| 1001 | LOGOUT_REQUEST | 로그아웃 요청 |
| 1002 | HEARTBEAT | 하트비트 (연결 유지) |
| 2000 | JOIN_ROOM_REQUEST | 방 입장 요청 |
| 2001 | LEAVE_ROOM_REQUEST | 방 퇴장 요청 |
| 2002 | ROOM_LIST_REQUEST | 방 목록 요청 |
| 3000 | CHAT_MESSAGE | 채팅 메시지 |
| 4000 | GAME_ACTION | 게임 액션 |

### 서버 → 클라이언트

| ID | 이름 | 설명 |
|----|------|------|
| 5000 | LOGIN_RESPONSE | 로그인 응답 |
| 5001 | LOGOUT_RESPONSE | 로그아웃 응답 |
| 5002 | HEARTBEAT_ACK | 하트비트 응답 |
| 6000 | JOIN_ROOM_RESPONSE | 방 입장 응답 |
| 6001 | LEAVE_ROOM_RESPONSE | 방 퇴장 응답 |
| 6002 | ROOM_LIST_RESPONSE | 방 목록 응답 |
| 6003 | PLAYER_JOINED | 플레이어 입장 알림 |
| 6004 | PLAYER_LEFT | 플레이어 퇴장 알림 |
| 7000 | CHAT_BROADCAST | 채팅 브로드캐스트 |
| 8000 | GAME_STATE_UPDATE | 게임 상태 업데이트 |
| 9000 | ERROR_RESPONSE | 에러 응답 |

## 패킷 상세

### LOGIN_REQUEST (1000)

클라이언트가 서버에 로그인을 요청합니다.

**Payload (JSON)**:
```json
{
  "username": "player123",
  "password": "hashed_password",
  "version": "1.0.0"
}
```

**필드**:
- `username` (string): 사용자 이름
- `password` (string): 해시된 패스워드
- `version` (string): 클라이언트 버전

### LOGIN_RESPONSE (5000)

서버가 로그인 결과를 응답합니다.

**Payload (JSON)**:
```json
{
  "success": true,
  "player_id": 12345,
  "session_token": "abc123xyz",
  "message": "Login successful"
}
```

**필드**:
- `success` (bool): 로그인 성공 여부
- `player_id` (uint64_t): 플레이어 고유 ID
- `session_token` (string): 세션 토큰
- `message` (string): 응답 메시지

### HEARTBEAT (1002)

클라이언트가 주기적으로 연결 상태를 확인합니다.

**Payload (JSON)**:
```json
{
  "timestamp": 1234567890
}
```

**필드**:
- `timestamp` (uint64_t): 클라이언트 타임스탬프

### HEARTBEAT_ACK (5002)

서버가 하트비트에 응답합니다.

**Payload (JSON)**:
```json
{
  "timestamp": 1234567890,
  "server_time": 1234567891
}
```

**필드**:
- `timestamp` (uint64_t): 클라이언트 타임스탬프 (에코)
- `server_time` (uint64_t): 서버 타임스탬프

### JOIN_ROOM_REQUEST (2000)

클라이언트가 방 입장을 요청합니다.

**Payload (JSON)**:
```json
{
  "room_id": 101,
  "password": ""
}
```

**필드**:
- `room_id` (uint32_t): 방 ID
- `password` (string): 방 비밀번호 (선택적)

### JOIN_ROOM_RESPONSE (6000)

서버가 방 입장 결과를 응답합니다.

**Payload (JSON)**:
```json
{
  "success": true,
  "room_id": 101,
  "room_name": "Beginner Room",
  "players": [
    {"id": 12345, "name": "player1"},
    {"id": 12346, "name": "player2"}
  ]
}
```

**필드**:
- `success` (bool): 입장 성공 여부
- `room_id` (uint32_t): 방 ID
- `room_name` (string): 방 이름
- `players` (array): 방에 있는 플레이어 목록

### CHAT_MESSAGE (3000)

클라이언트가 채팅 메시지를 전송합니다.

**Payload (JSON)**:
```json
{
  "message": "Hello, world!",
  "room_id": 101
}
```

**필드**:
- `message` (string): 채팅 내용
- `room_id` (uint32_t): 대상 방 ID

### CHAT_BROADCAST (7000)

서버가 채팅 메시지를 브로드캐스트합니다.

**Payload (JSON)**:
```json
{
  "player_id": 12345,
  "player_name": "player1",
  "message": "Hello, world!",
  "timestamp": 1234567890
}
```

**필드**:
- `player_id` (uint64_t): 발신자 ID
- `player_name` (string): 발신자 이름
- `message` (string): 채팅 내용
- `timestamp` (uint64_t): 서버 타임스탬프

### ERROR_RESPONSE (9000)

서버가 에러를 응답합니다.

**Payload (JSON)**:
```json
{
  "error_code": 1001,
  "error_message": "Invalid credentials",
  "details": "Username or password is incorrect"
}
```

**필드**:
- `error_code` (uint16_t): 에러 코드
- `error_message` (string): 에러 메시지
- `details` (string): 상세 정보

## 에러 코드

| 코드 | 이름 | 설명 |
|------|------|------|
| 1000 | UNKNOWN_ERROR | 알 수 없는 에러 |
| 1001 | INVALID_CREDENTIALS | 잘못된 인증 정보 |
| 1002 | SESSION_EXPIRED | 세션 만료 |
| 1003 | INVALID_PACKET | 잘못된 패킷 |
| 2000 | ROOM_NOT_FOUND | 방을 찾을 수 없음 |
| 2001 | ROOM_FULL | 방이 가득 찼음 |
| 2002 | ALREADY_IN_ROOM | 이미 방에 있음 |
| 3000 | PLAYER_NOT_FOUND | 플레이어를 찾을 수 없음 |

## 연결 플로우

```
Client                          Server
  │                               │
  ├──── TCP Connect ─────────────>│
  │<──── Connection Accepted ─────┤
  │                               │
  ├──── LOGIN_REQUEST ───────────>│
  │<──── LOGIN_RESPONSE ───────────┤
  │                               │
  ├──── JOIN_ROOM_REQUEST ───────>│
  │<──── JOIN_ROOM_RESPONSE ───────┤
  │<──── PLAYER_JOINED (Broadcast)┤
  │                               │
  ├──── HEARTBEAT ───────────────>│
  │<──── HEARTBEAT_ACK ────────────┤
  │                               │
  ├──── CHAT_MESSAGE ────────────>│
  │<──── CHAT_BROADCAST (All) ────┤
  │                               │
  ├──── LOGOUT_REQUEST ──────────>│
  │<──── LOGOUT_RESPONSE ──────────┤
  │                               │
  ├──── TCP Disconnect ──────────>│
  │                               │
```

## 보안 고려사항

1. **패킷 크기 제한**: 최대 64KB로 제한하여 메모리 공격 방지
2. **Rate Limiting**: 클라이언트당 초당 패킷 수 제한
3. **패킷 검증**: 모든 필드 값 범위 검증
4. **암호화**: TLS/SSL 사용 권장 (향후 구현)

## 직렬화/역직렬화

패킷 페이로드는 JSON 형식을 사용합니다:
- **장점**: 가독성, 디버깅 용이, 확장성
- **단점**: 바이너리 대비 크기 큼

향후 성능 최적화가 필요한 경우 Protocol Buffers로 전환 고려 가능합니다.
