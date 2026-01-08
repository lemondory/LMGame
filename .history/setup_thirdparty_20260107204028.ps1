# ThirdParty Library Installation Script
# PowerShell Script

# Set UTF-8 encoding for console output
[Console]::OutputEncoding = [System.Text.Encoding]::UTF8
$OutputEncoding = [System.Text.Encoding]::UTF8

Write-Host "=====================================" -ForegroundColor Cyan
Write-Host "ThirdParty Library Setup" -ForegroundColor Cyan
Write-Host "=====================================" -ForegroundColor Cyan
Write-Host ""

# Check if running in project root
if (-not (Test-Path "CMakeLists.txt")) {
    Write-Host "[ERROR] Please run this script from project root directory" -ForegroundColor Red
    Write-Host "        Current directory must contain CMakeLists.txt" -ForegroundColor Yellow
    exit 1
}

# Check ThirdParty directory
if (-not (Test-Path "ThirdParty")) {
    Write-Host "[ERROR] ThirdParty directory not found" -ForegroundColor Red
    exit 1
}

# Check if Git repository is initialized
if (-not (Test-Path ".git")) {
    Write-Host "[WARNING] This is not a Git repository" -ForegroundColor Yellow
    Write-Host "          Git submodules require a Git repository" -ForegroundColor Yellow
    Write-Host ""
    $response = Read-Host "Initialize Git repository now? (Y/N)"
    if ($response -eq "Y" -or $response -eq "y") {
        Write-Host "Initializing Git repository..." -ForegroundColor Yellow
        git init
        git add .
        git commit -m "Initial project structure"
        Write-Host "[OK] Git repository initialized" -ForegroundColor Green
        Write-Host ""
    }
    else {
        Write-Host "[ERROR] Git repository is required for submodules" -ForegroundColor Red
        Write-Host ""
        Write-Host "Please run:" -ForegroundColor Yellow
        Write-Host "  git init" -ForegroundColor White
        Write-Host "  git add ." -ForegroundColor White
        Write-Host "  git commit -m 'Initial commit'" -ForegroundColor White
        Write-Host "  .\setup_thirdparty.ps1" -ForegroundColor White
        exit 1
    }
}

# ASIO 설치
Write-Host "[1/3] ASIO 설치 중..." -ForegroundColor Yellow
if (Test-Path "ThirdParty/asio/.git") {
    Write-Host "  - 이미 설치되어 있음, 업데이트 확인 중..." -ForegroundColor Gray
    git submodule update --remote ThirdParty/asio
}
else {
    git submodule add https://github.com/chriskohlhoff/asio.git ThirdParty/asio 2>$null
    if ($LASTEXITCODE -eq 0) {
        Write-Host "  - ASIO 추가 완료" -ForegroundColor Green
    }
    else {
        Write-Host "  - ASIO 이미 존재, 초기화 중..." -ForegroundColor Gray
    }
}

# nlohmann-json 설치
Write-Host "[2/3] nlohmann-json 설치 중..." -ForegroundColor Yellow
if (Test-Path "ThirdParty/json/.git") {
    Write-Host "  - 이미 설치되어 있음, 업데이트 확인 중..." -ForegroundColor Gray
    git submodule update --remote ThirdParty/json
}
else {
    git submodule add https://github.com/nlohmann/json.git ThirdParty/json 2>$null
    if ($LASTEXITCODE -eq 0) {
        Write-Host "  - nlohmann-json 추가 완료" -ForegroundColor Green
    }
    else {
        Write-Host "  - nlohmann-json 이미 존재, 초기화 중..." -ForegroundColor Gray
    }
}

# spdlog 설치
Write-Host "[3/3] spdlog 설치 중..." -ForegroundColor Yellow
if (Test-Path "ThirdParty/spdlog/.git") {
    Write-Host "  - 이미 설치되어 있음, 업데이트 확인 중..." -ForegroundColor Gray
    git submodule update --remote ThirdParty/spdlog
}
else {
    git submodule add https://github.com/gabime/spdlog.git ThirdParty/spdlog 2>$null
    if ($LASTEXITCODE -eq 0) {
        Write-Host "  - spdlog 추가 완료" -ForegroundColor Green
    }
    else {
        Write-Host "  - spdlog 이미 존재, 초기화 중..." -ForegroundColor Gray
    }
}

# 서브모듈 초기화 및 업데이트
Write-Host ""
Write-Host "서브모듈 초기화 및 업데이트 중..." -ForegroundColor Yellow
git submodule update --init --recursive

Write-Host ""
Write-Host "=====================================" -ForegroundColor Cyan
Write-Host "설치 확인" -ForegroundColor Cyan
Write-Host "=====================================" -ForegroundColor Cyan

# 설치 확인
$allOk = $true

if (Test-Path "ThirdParty/asio/asio/include/asio.hpp") {
    Write-Host "[OK] ASIO 설치 확인" -ForegroundColor Green
}
else {
    Write-Host "[FAIL] ASIO 설치 실패" -ForegroundColor Red
    $allOk = $false
}

if (Test-Path "ThirdParty/json/include/nlohmann/json.hpp") {
    Write-Host "[OK] nlohmann-json 설치 확인" -ForegroundColor Green
}
else {
    Write-Host "[FAIL] nlohmann-json 설치 실패" -ForegroundColor Red
    $allOk = $false
}

if (Test-Path "ThirdParty/spdlog/include/spdlog/spdlog.h") {
    Write-Host "[OK] spdlog 설치 확인" -ForegroundColor Green
}
else {
    Write-Host "[FAIL] spdlog 설치 실패" -ForegroundColor Red
    $allOk = $false
}

Write-Host ""
if ($allOk) {
    Write-Host "=====================================" -ForegroundColor Green
    Write-Host "모든 라이브러리 설치 완료!" -ForegroundColor Green
    Write-Host "=====================================" -ForegroundColor Green
    Write-Host ""
    Write-Host "다음 단계:" -ForegroundColor Cyan
    Write-Host "  1. cmake -S . -B Build" -ForegroundColor White
    Write-Host "  2. cmake --build Build --config Debug" -ForegroundColor White
}
else {
    Write-Host "=====================================" -ForegroundColor Red
    Write-Host "일부 라이브러리 설치 실패" -ForegroundColor Red
    Write-Host "=====================================" -ForegroundColor Red
    Write-Host ""
    Write-Host "해결 방법:" -ForegroundColor Yellow
    Write-Host "  ThirdParty/README.md 문서를 참조하세요" -ForegroundColor White
    exit 1
}
