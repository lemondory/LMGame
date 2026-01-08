# GitHub 저장소 업로드 가이드

이 문서는 게임 서버 프로젝트를 GitHub에 업로드하는 전체 과정을 단계별로 설명합니다.

## 전제 조건

- Git이 설치되어 있어야 합니다
- GitHub 계정이 있어야 합니다
- PowerShell 또는 Git Bash에서 실행

## 단계별 가이드

### 1단계: Git 저장소 초기화 확인

프로젝트가 이미 Git 저장소로 초기화되어 있는지 확인합니다.

```powershell
# 프로젝트 루트로 이동
cd E:\Work\Server

# Git 저장소 확인
git status
```

**결과**:
- `.git` 폴더가 있으면: 이미 초기화됨 → 2단계로
- 없으면: 아래 명령어 실행

```powershell
# Git 저장소 초기화
git init
```

### 2단계: .gitignore 파일 확인

불필요한 파일이 업로드되지 않도록 `.gitignore`를 확인합니다.

```powershell
# .gitignore 내용 확인
cat .gitignore
```

현재 프로젝트의 `.gitignore`는 다음을 제외합니다:
- `Build/` - 빌드 결과물
- `logs/` - 로그 파일
- IDE 설정 파일 (`.vs`, `.vscode` 등)
- 바이너리 파일 (`.exe`, `.dll`, `.lib` 등)

### 3단계: ThirdParty 서브모듈 초기화 (중요!)

ThirdParty 라이브러리가 Git 서브모듈로 설정되어 있는지 확인합니다.

```powershell
# 서브모듈 상태 확인
git submodule status
```

**서브모듈이 없으면** 다시 추가:

```powershell
# ThirdParty 라이브러리를 서브모듈로 추가
git submodule add https://github.com/chriskohlhoff/asio.git ThirdParty/asio
git submodule add https://github.com/nlohmann/json.git ThirdParty/json
git submodule add https://github.com/gabime/spdlog.git ThirdParty/spdlog
```

### 4단계: GitHub에 새 저장소 생성

1. **GitHub 웹사이트 접속**: https://github.com
2. **New repository** 클릭
3. 저장소 정보 입력:
   - **Repository name**: `GameServer` (원하는 이름)
   - **Description**: "C++ Game Server with ASIO" (선택)
   - **Public/Private**: 선택
   - ⚠️ **README, .gitignore, license 추가 안 함** (이미 프로젝트에 있음)
4. **Create repository** 클릭

### 5단계: 원격 저장소 연결

GitHub에서 생성한 저장소 URL을 복사합니다.

```powershell
# 원격 저장소 추가 (USERNAME과 REPOSITORY를 실제 값으로 변경)
git remote add origin https://github.com/USERNAME/REPOSITORY.git

# 예시:
# git remote add origin https://github.com/lemondory/GameServer.git
```

**원격 저장소 확인**:

```powershell
git remote -v
```

### 6단계: 파일 추가 및 첫 커밋

```powershell
# 모든 파일을 스테이징 영역에 추가
git add .

# 커밋 생성
git commit -m "Initial commit: C++ Game Server with ASIO, Common, and NetworkLib"
```

**커밋 메시지 작성 팁**:
- 명확하고 간결하게
- 영어 또는 한국어 일관성 유지
- 예: `"feat: Add Common module with Packet and Logger"`

### 7단계: 브랜치 이름 변경 (선택)

GitHub의 기본 브랜치가 `main`인 경우:

```powershell
# 현재 브랜치를 main으로 변경
git branch -M main
```

### 8단계: GitHub에 Push

```powershell
# 원격 저장소에 업로드
git push -u origin main
```

**처음 push 시 인증 요구**:
- **Username**: GitHub 사용자명
- **Password**: Personal Access Token (PAT) 사용
  - GitHub Settings > Developer settings > Personal access tokens에서 생성

### 9단계: 업로드 확인

GitHub 저장소 페이지를 새로고침하여 파일이 업로드되었는지 확인합니다.

## 이후 변경사항 업로드

프로젝트를 수정한 후 GitHub에 업로드하는 방법:

```powershell
# 1. 변경된 파일 확인
git status

# 2. 변경된 파일 추가
git add .

# 3. 커밋
git commit -m "feat: Add TcpServer and Session classes"

# 4. Push
git push
```

## 서브모듈과 함께 클론하기

다른 PC에서 프로젝트를 클론할 때:

```powershell
# 서브모듈과 함께 클론
git clone --recurse-submodules https://github.com/USERNAME/REPOSITORY.git

# 이미 클론했다면 서브모듈 초기화
git submodule update --init --recursive
```

## 일반적인 Git 명령어

### 상태 확인

```powershell
git status                    # 변경된 파일 확인
git log --oneline            # 커밋 히스토리 확인
git diff                     # 변경 내용 확인
```

### 브랜치 관리

```powershell
git branch                   # 브랜치 목록
git branch feature-name      # 새 브랜치 생성
git checkout feature-name    # 브랜치 전환
git checkout -b feature-name # 브랜치 생성 및 전환
```

### 변경 취소

```powershell
git restore <file>           # 파일 변경 취소
git reset HEAD~1             # 마지막 커밋 취소 (변경사항 유지)
git reset --hard HEAD~1      # 마지막 커밋 취소 (변경사항 삭제)
```

## 문제 해결

### 1. Push 시 인증 실패

**문제**: `Authentication failed`

**해결**:
1. GitHub Settings > Developer settings > Personal access tokens
2. **Generate new token (classic)**
3. 권한 선택: `repo` 전체 체크
4. 토큰 생성 후 복사 (다시 볼 수 없으니 안전한 곳에 저장)
5. Push 시 Password에 토큰 입력

### 2. 서브모듈이 비어있음

**문제**: ThirdParty 폴더가 비어있음

**해결**:
```powershell
git submodule update --init --recursive
```

### 3. 파일이 너무 큼

**문제**: `file size exceeds 100 MB`

**해결**:
- `.gitignore`에 추가
- 이미 추가된 파일 제거:
```powershell
git rm --cached <file>
git commit -m "Remove large file"
```

### 4. 원격 저장소 URL 변경

```powershell
# 현재 URL 확인
git remote get-url origin

# URL 변경
git remote set-url origin https://github.com/NEW-USERNAME/NEW-REPO.git
```

## README.md 작성 팁

GitHub 저장소의 첫인상을 결정하는 README.md:

```markdown
# C++ Game Server

ASIO 기반의 비동기 TCP 게임 서버

## 기능

- ✅ ASIO 기반 비동기 네트워크
- ✅ Common 모듈 (Packet, Logger)
- ✅ Echo 서버 구현
- 🚧 Client Test Tool (개발 중)

## 빌드

\`\`\`powershell
# ThirdParty 라이브러리 설치
.\setup_thirdparty.ps1

# CMake 빌드
cmake -S . -B Build
cmake --build Build --config Debug
\`\`\`

## 실행

\`\`\`powershell
.\Build\GameServer\Debug\GameServer.exe
\`\`\`

## 기술 스택

- C++17
- ASIO (Standalone)
- nlohmann-json
- spdlog
```

## 베스트 프랙티스

### 커밋 메시지 컨벤션

```
feat: 새로운 기능 추가
fix: 버그 수정
docs: 문서 수정
refactor: 코드 리팩토링
test: 테스트 추가/수정
chore: 빌드, 설정 변경

예시:
feat: Add Session class for client connection management
fix: Fix packet parsing bug in DoRead
docs: Update NetworkProtocol.md with new packet IDs
```

### .gitignore 추가 항목

```gitignore
# 로그
logs/
*.log

# 빌드
Build/
out/

# Visual Studio
.vs/
*.user
*.suo

# CMake
CMakeCache.txt
CMakeFiles/
```

## 추가 리소스

- [Git 공식 문서](https://git-scm.com/doc)
- [GitHub 가이드](https://guides.github.com/)
- [Git 서브모듈 가이드](https://git-scm.com/book/en/v2/Git-Tools-Submodules)
