# 테스트 가이드

## 개요

이 문서는 ClientTestTool을 사용한 서버 테스트 방법을 설명합니다.

## ClientTestTool 소개

ClientTestTool은 게임 서버를 테스트하기 위한 클라이언트 시뮬레이터입니다.

**주요 기능**:
- 대화형 명령어 모드
- 스크립트 기반 자동 테스트
- 다중 클라이언트 시뮬레이션
- 부하 테스트

## 기본 사용법

### 1. 서버 실행

먼저 GameServer를 실행합니다:

```powershell
cd Build\GameServer\Release
.\GameServer.exe
```

서버가 시작되면 다음과 같은 로그를 볼 수 있습니다:
```
[INFO] Server starting on port 8080
[INFO] IO threads: 4
[INFO] Server ready to accept connections
```

### 2. ClientTestTool 실행

별도의 터미널에서 ClientTestTool을 실행합니다:

```powershell
cd Build\ClientTestTool\Release
.\ClientTestTool.exe
```

## 대화형 모드

### 연결

```
> connect localhost 8080
[OK] Connected to localhost:8080
```

### 로그인

```
> login player1 password123
[OK] Login successful
Player ID: 12345
Session Token: abc123xyz
```

### 방 입장

```
> join_room 101
[OK] Joined room: Beginner Room
Players in room: player1, player2
```

### 채팅 전송

```
> send_chat "Hello, everyone!"
[OK] Message sent
```

### 연결 해제

```
> disconnect
[OK] Disconnected from server
```

### 종료

```
> exit
Goodbye!
```

## 명령어 목록

| 명령어 | 인자 | 설명 |
|--------|------|------|
| `connect` | `<host> <port>` | 서버에 연결 |
| `disconnect` | | 서버에서 연결 해제 |
| `login` | `<username> <password>` | 로그인 |
| `logout` | | 로그아웃 |
| `join_room` | `<room_id>` | 방 입장 |
| `leave_room` | | 방 퇴장 |
| `room_list` | | 방 목록 조회 |
| `send_chat` | `<message>` | 채팅 전송 |
| `send_packet` | `<packet_id> <json>` | 커스텀 패킷 전송 |
| `help` | | 명령어 도움말 |
| `exit` | | 프로그램 종료 |

## 스크립트 모드

### 스크립트 파일 형식

스크립트 파일은 한 줄에 하나의 명령어를 포함합니다:

```
# login_test.txt
connect localhost 8080
sleep 100
login testuser password123
sleep 100
logout
disconnect
```

### 스크립트 실행

```powershell
.\ClientTestTool.exe --script scripts\login_test.txt
```

### 사용 가능한 스크립트 명령어

- `connect <host> <port>`: 서버 연결
- `disconnect`: 연결 해제
- `login <username> <password>`: 로그인
- `logout`: 로그아웃
- `join_room <room_id>`: 방 입장
- `leave_room`: 방 퇴장
- `send_chat <message>`: 채팅 전송
- `send_packet <packet_id> <json>`: 커스텀 패킷
- `sleep <ms>`: 대기 (밀리초)
- `expect <packet_id>`: 패킷 수신 대기
- `#`: 주석

## 자동 테스트 시나리오

### 로그인 테스트

```
# scripts/login_test.txt
connect localhost 8080
sleep 100
login user1 pass1
expect 5000
sleep 100
logout
disconnect
```

실행:
```powershell
.\ClientTestTool.exe --script scripts\login_test.txt
```

### 채팅 테스트

```
# scripts/chat_test.txt
connect localhost 8080
login user1 pass1
join_room 101
sleep 200
send_chat "Test message 1"
sleep 100
send_chat "Test message 2"
sleep 100
leave_room
logout
disconnect
```

### 방 입장/퇴장 테스트

```
# scripts/room_test.txt
connect localhost 8080
login user1 pass1
room_list
join_room 101
expect 6000
sleep 500
leave_room
expect 6001
logout
disconnect
```

## 부하 테스트

### 다중 클라이언트 시뮬레이션

```powershell
# 100명의 동시 접속자 시뮬레이션
.\ClientTestTool.exe --stress 100 --script scripts\stress_test.txt
```

### 스트레스 테스트 스크립트

```
# scripts/stress_test.txt
connect localhost 8080
login user_{ID} password
sleep 100
join_room 101
sleep 500
send_chat "Hello from user {ID}"
sleep 1000
leave_room
logout
disconnect
```

`{ID}`는 클라이언트 인덱스로 자동 치환됩니다.

### 부하 테스트 메트릭

ClientTestTool은 다음 메트릭을 수집합니다:

- **연결 성공률**: 성공한 연결 / 전체 시도
- **평균 응답 시간**: 패킷 전송 후 응답까지의 시간
- **처리량**: 초당 처리된 패킷 수
- **에러율**: 실패한 요청 비율

결과는 `test_results.json`에 저장됩니다.

## 커스텀 패킷 전송

### send_packet 명령어

```
> send_packet 1000 {"username":"test","password":"1234","version":"1.0.0"}
[OK] Packet sent: ID=1000, Size=58
```

### JSON 형식

패킷 페이로드는 JSON 형식으로 작성합니다:

```json
{
  "field1": "value",
  "field2": 123,
  "field3": true
}
```

## 로그 및 디버깅

### 로그 레벨 설정

```powershell
# 상세 로그
.\ClientTestTool.exe --log-level debug

# 에러만
.\ClientTestTool.exe --log-level error
```

### 패킷 덤프

모든 송수신 패킷을 파일에 저장:

```powershell
.\ClientTestTool.exe --dump-packets packets.log
```

### 타임스탬프 로깅

```powershell
.\ClientTestTool.exe --timestamp
```

출력 예시:
```
[2026-01-07 20:15:30.123] [INFO] Connected to server
[2026-01-07 20:15:30.234] [SEND] Packet ID: 1000
[2026-01-07 20:15:30.345] [RECV] Packet ID: 5000
```

## 예제 테스트 케이스

### 테스트 1: 기본 연결 테스트

**목적**: 서버가 정상적으로 연결을 수락하는지 확인

```
connect localhost 8080
sleep 100
disconnect
```

**기대 결과**: 연결 성공

### 테스트 2: 로그인 실패 테스트

**목적**: 잘못된 인증 정보로 로그인 실패 확인

```
connect localhost 8080
login invalid_user wrong_password
expect 9000
disconnect
```

**기대 결과**: ERROR_RESPONSE (9000) 수신

### 테스트 3: 동시 접속 테스트

**목적**: 100명의 동시 접속자 처리 확인

```powershell
.\ClientTestTool.exe --stress 100 --script scripts\concurrent_test.txt
```

**기대 결과**: 모든 클라이언트 연결 성공, 응답 시간 < 100ms

### 테스트 4: 장시간 연결 유지 테스트

**목적**: 하트비트를 통한 연결 유지 확인

```
connect localhost 8080
login user1 pass1
sleep 60000
# 1분 후에도 연결 유지 확인
send_chat "Still connected"
disconnect
```

**기대 결과**: 연결 유지, 메시지 전송 성공

## CI/CD 통합

### GitHub Actions 예시

```yaml
name: Server Tests

on: [push, pull_request]

jobs:
  test:
    runs-on: ubuntu-latest
    steps:
      - uses: actions/checkout@v2
      - name: Build Server
        run: |
          cmake -S . -B build
          cmake --build build
      - name: Start Server
        run: |
          ./build/GameServer/GameServer &
          sleep 2
      - name: Run Tests
        run: |
          ./build/ClientTestTool/ClientTestTool --script scripts/ci_test.txt
      - name: Stop Server
        run: killall GameServer
```

## 문제 해결

### "Connection refused"

- **원인**: 서버가 실행되지 않음
- **해결**: GameServer 먼저 실행

### "Timeout waiting for packet"

- **원인**: 서버가 응답하지 않음
- **해결**: 서버 로그 확인, 패킷 ID 확인

### "Invalid packet format"

- **원인**: JSON 형식이 잘못됨
- **해결**: JSON 문법 검증

## 추가 기능 (향후 구현)

- [ ] GUI 모드
- [ ] 실시간 메트릭 대시보드
- [ ] 자동 회귀 테스트
- [ ] 성능 비교 리포트
