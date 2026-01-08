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

# Install ASIO
Write-Host "[1/3] Installing ASIO..." -ForegroundColor Yellow
if (Test-Path "ThirdParty/asio/.git") {
    Write-Host "  - Already installed, checking for updates..." -ForegroundColor Gray
    git submodule update --remote ThirdParty/asio
}
else {
    git submodule add https://github.com/chriskohlhoff/asio.git ThirdParty/asio 2>$null
    if ($LASTEXITCODE -eq 0) {
        Write-Host "  - ASIO added successfully" -ForegroundColor Green
    }
    else {
        Write-Host "  - ASIO already exists, initializing..." -ForegroundColor Gray
    }
}

# Install nlohmann-json
Write-Host "[2/3] Installing nlohmann-json..." -ForegroundColor Yellow
if (Test-Path "ThirdParty/json/.git") {
    Write-Host "  - Already installed, checking for updates..." -ForegroundColor Gray
    git submodule update --remote ThirdParty/json
}
else {
    git submodule add https://github.com/nlohmann/json.git ThirdParty/json 2>$null
    if ($LASTEXITCODE -eq 0) {
        Write-Host "  - nlohmann-json added successfully" -ForegroundColor Green
    }
    else {
        Write-Host "  - nlohmann-json already exists, initializing..." -ForegroundColor Gray
    }
}

# Install spdlog
Write-Host "[3/3] Installing spdlog..." -ForegroundColor Yellow
if (Test-Path "ThirdParty/spdlog/.git") {
    Write-Host "  - Already installed, checking for updates..." -ForegroundColor Gray
    git submodule update --remote ThirdParty/spdlog
}
else {
    git submodule add https://github.com/gabime/spdlog.git ThirdParty/spdlog 2>$null
    if ($LASTEXITCODE -eq 0) {
        Write-Host "  - spdlog added successfully" -ForegroundColor Green
    }
    else {
        Write-Host "  - spdlog already exists, initializing..." -ForegroundColor Gray
    }
}

# Initialize and update submodules
Write-Host ""
Write-Host "Initializing and updating submodules..." -ForegroundColor Yellow
git submodule update --init --recursive

Write-Host ""
Write-Host "=====================================" -ForegroundColor Cyan
Write-Host "Installation Verification" -ForegroundColor Cyan
Write-Host "=====================================" -ForegroundColor Cyan

# Verify installation
$allOk = $true

if (Test-Path "ThirdParty/asio/asio/include/asio.hpp") {
    Write-Host "[OK] ASIO installed successfully" -ForegroundColor Green
}
else {
    Write-Host "[FAIL] ASIO installation failed" -ForegroundColor Red
    $allOk = $false
}

if (Test-Path "ThirdParty/json/include/nlohmann/json.hpp") {
    Write-Host "[OK] nlohmann-json installed successfully" -ForegroundColor Green
}
else {
    Write-Host "[FAIL] nlohmann-json installation failed" -ForegroundColor Red
    $allOk = $false
}

if (Test-Path "ThirdParty/spdlog/include/spdlog/spdlog.h") {
    Write-Host "[OK] spdlog installed successfully" -ForegroundColor Green
}
else {
    Write-Host "[FAIL] spdlog installation failed" -ForegroundColor Red
    $allOk = $false
}

Write-Host ""
if ($allOk) {
    Write-Host "=====================================" -ForegroundColor Green
    Write-Host "All libraries installed successfully!" -ForegroundColor Green
    Write-Host "=====================================" -ForegroundColor Green
    Write-Host ""
    Write-Host "Next steps:" -ForegroundColor Cyan
    Write-Host "  1. cmake -S . -B Build" -ForegroundColor White
    Write-Host "  2. cmake --build Build --config Debug" -ForegroundColor White
}
else {
    Write-Host "=====================================" -ForegroundColor Red
    Write-Host "Some libraries failed to install" -ForegroundColor Red
    Write-Host "=====================================" -ForegroundColor Red
    Write-Host ""
    Write-Host "Solution:" -ForegroundColor Yellow
    Write-Host "  Please refer to ThirdParty/README.md" -ForegroundColor White
    exit 1
}
