# Twitch Bot Control Center - Windows Standalone Build Script (PowerShell)
# This script builds a fully portable Windows EXE with all dependencies statically linked

param(
    [string]$QtPath = "C:\Qt\6.7.0\msvc2022_64",
    [string]$VcpkgPath = "C:\vcpkg"
)

$ErrorActionPreference = "Stop"

Write-Host ""
Write-Host "==========================================" -ForegroundColor Cyan
Write-Host "Twitch Bot Control Center - Windows Build" -ForegroundColor Cyan
Write-Host "==========================================" -ForegroundColor Cyan
Write-Host ""

# Function to check if command exists
function Test-CommandExists {
    param($command)
    try {
        if (Get-Command $command -ErrorAction Stop) {
            return $true
        }
    }
    catch {
        return $false
    }
}

# Check for required tools
Write-Host "Checking for required tools..." -ForegroundColor Yellow

if (-not (Test-CommandExists cmake)) {
    Write-Host "ERROR: CMake not found. Please install from https://cmake.org/download/" -ForegroundColor Red
    exit 1
}
Write-Host "✓ CMake found" -ForegroundColor Green

if (-not (Test-CommandExists cl)) {
    Write-Host "ERROR: Visual Studio C++ compiler not found." -ForegroundColor Red
    Write-Host "Please install Visual Studio 2019 or 2022 with C++ support." -ForegroundColor Red
    exit 1
}
Write-Host "✓ Visual Studio compiler found" -ForegroundColor Green

# Check for Qt6
if (-not (Test-Path "$QtPath\lib\cmake\Qt6")) {
    Write-Host "ERROR: Qt6 not found at $QtPath" -ForegroundColor Red
    Write-Host "Please install Qt6 from https://www.qt.io/download" -ForegroundColor Red
    exit 1
}
Write-Host "✓ Qt6 found at: $QtPath" -ForegroundColor Green

# Check for vcpkg
if (-not (Test-Path "$VcpkgPath\installed\x64-windows-static\lib")) {
    Write-Host ""
    Write-Host "WARNING: vcpkg dependencies not found." -ForegroundColor Yellow
    Write-Host "Installing dependencies with vcpkg..." -ForegroundColor Yellow
    
    if (-not (Test-Path $VcpkgPath)) {
        Write-Host "Cloning vcpkg..." -ForegroundColor Yellow
        Set-Location C:\
        git clone https://github.com/Microsoft/vcpkg.git
        Set-Location $VcpkgPath
        .\bootstrap-vcpkg.bat
    }
    
    Write-Host "Installing packages..." -ForegroundColor Yellow
    & "$VcpkgPath\vcpkg" install curl:x64-windows-static nlohmann-json:x64-windows-static sqlite3:x64-windows-static
}

Write-Host ""
Write-Host "==========================================" -ForegroundColor Cyan
Write-Host "Building Project" -ForegroundColor Cyan
Write-Host "==========================================" -ForegroundColor Cyan
Write-Host ""

# Create build directory
if (Test-Path "build") {
    Write-Host "Removing old build directory..." -ForegroundColor Yellow
    Remove-Item -Recurse -Force "build"
}

New-Item -ItemType Directory -Path "build" | Out-Null
Set-Location "build"

# Configure with CMake for static linking
Write-Host "Running CMake configuration..." -ForegroundColor Yellow

$cmakeArgs = @(
    "..",
    "-G", "Visual Studio 17 2022",
    "-A", "x64",
    "-DCMAKE_BUILD_TYPE=Release",
    "-DQt6_DIR=$QtPath\lib\cmake\Qt6",
    "-DCMAKE_PREFIX_PATH=$QtPath;$VcpkgPath\installed\x64-windows-static",
    "-DCMAKE_TOOLCHAIN_FILE=$VcpkgPath\scripts\buildsystems\vcpkg.cmake",
    "-DVCPKG_TARGET_TRIPLET=x64-windows-static"
)

& cmake @cmakeArgs

if ($LASTEXITCODE -ne 0) {
    Write-Host "ERROR: CMake configuration failed" -ForegroundColor Red
    exit 1
}

Write-Host ""
Write-Host "Building application (Release mode)..." -ForegroundColor Yellow

& cmake --build . --config Release -j 4

if ($LASTEXITCODE -ne 0) {
    Write-Host "ERROR: Build failed" -ForegroundColor Red
    exit 1
}

Write-Host ""
Write-Host "==========================================" -ForegroundColor Cyan
Write-Host "Build Complete!" -ForegroundColor Cyan
Write-Host "==========================================" -ForegroundColor Cyan
Write-Host ""

$exePath = "Release\twitch-bot-cpp.exe"

if (Test-Path $exePath) {
    $fileSize = (Get-Item $exePath).Length
    $fileSizeMB = [math]::Round($fileSize / 1MB, 2)
    
    Write-Host "✓ Executable created: $exePath" -ForegroundColor Green
    Write-Host ""
    Write-Host "Size: $fileSizeMB MB" -ForegroundColor Cyan
    Write-Host ""
    Write-Host "To run the application:" -ForegroundColor Yellow
    Write-Host "  .\$exePath" -ForegroundColor White
    Write-Host ""
    Write-Host "This is a fully portable executable - no installation needed!" -ForegroundColor Green
    Write-Host "You can copy it to any Windows machine and run it directly." -ForegroundColor Green
} else {
    Write-Host "ERROR: Executable not found at $exePath" -ForegroundColor Red
    exit 1
}
