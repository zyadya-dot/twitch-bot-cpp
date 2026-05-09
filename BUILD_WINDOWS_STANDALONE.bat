@echo off
REM Twitch Bot Control Center - Windows Standalone Build Script
REM This script builds a fully portable Windows EXE with all dependencies statically linked

setlocal enabledelayedexpansion

echo.
echo ==========================================
echo Twitch Bot Control Center - Windows Build
echo ==========================================
echo.

REM Check if required tools are installed
echo Checking for required tools...

where cmake >nul 2>&1
if errorlevel 1 (
    echo ERROR: CMake not found. Please install CMake from https://cmake.org/download/
    pause
    exit /b 1
)

where cl >nul 2>&1
if errorlevel 1 (
    echo ERROR: Visual Studio C++ compiler not found.
    echo Please install Visual Studio 2019 or 2022 with C++ support.
    pause
    exit /b 1
)

echo ✓ CMake found
echo ✓ Visual Studio compiler found

REM Check for Qt6
if not exist "C:\Qt\6.7.0\msvc2022_64" (
    if not exist "C:\Qt\6.6.0\msvc2022_64" (
        echo.
        echo ERROR: Qt6 not found in standard location.
        echo Please install Qt6 from https://www.qt.io/download
        echo Expected location: C:\Qt\6.7.0\msvc2022_64 or C:\Qt\6.6.0\msvc2022_64
        pause
        exit /b 1
    )
    set "QT_PATH=C:\Qt\6.6.0\msvc2022_64"
) else (
    set "QT_PATH=C:\Qt\6.7.0\msvc2022_64"
)

echo ✓ Qt6 found at: !QT_PATH!

REM Check for vcpkg dependencies
if not exist "C:\vcpkg\installed\x64-windows\lib" (
    echo.
    echo WARNING: vcpkg dependencies not found.
    echo Installing dependencies with vcpkg...
    
    if not exist "C:\vcpkg" (
        echo Cloning vcpkg...
        cd C:\
        git clone https://github.com/Microsoft/vcpkg.git
        cd vcpkg
        call .\bootstrap-vcpkg.bat
    )
    
    echo Installing packages...
    C:\vcpkg\vcpkg install curl:x64-windows-static nlohmann-json:x64-windows-static sqlite3:x64-windows-static
)

echo.
echo ==========================================
echo Building Project
echo ==========================================
echo.

REM Create build directory
if exist build (
    echo Removing old build directory...
    rmdir /s /q build
)

mkdir build
cd build

REM Configure with CMake for static linking
echo Running CMake configuration...
cmake .. ^
    -G "Visual Studio 17 2022" ^
    -A x64 ^
    -DCMAKE_BUILD_TYPE=Release ^
    -DQt6_DIR="!QT_PATH!\lib\cmake\Qt6" ^
    -DCMAKE_PREFIX_PATH="!QT_PATH!;C:\vcpkg\installed\x64-windows-static" ^
    -DCMAKE_TOOLCHAIN_FILE="C:\vcpkg\scripts\buildsystems\vcpkg.cmake" ^
    -DVCPKG_TARGET_TRIPLET="x64-windows-static"

if errorlevel 1 (
    echo ERROR: CMake configuration failed
    pause
    exit /b 1
)

echo.
echo Building application (Release mode)...
cmake --build . --config Release -j 4

if errorlevel 1 (
    echo ERROR: Build failed
    pause
    exit /b 1
)

echo.
echo ==========================================
echo Build Complete!
echo ==========================================
echo.

set "EXE_PATH=Release\twitch-bot-cpp.exe"

if exist "!EXE_PATH!" (
    echo ✓ Executable created: !EXE_PATH!
    echo.
    echo Size: 
    for %%A in ("!EXE_PATH!") do echo   %%~zA bytes
    echo.
    echo To run the application:
    echo   !EXE_PATH!
    echo.
    echo This is a fully portable executable - no installation needed!
    echo You can copy it to any Windows machine and run it directly.
) else (
    echo ERROR: Executable not found at !EXE_PATH!
    pause
    exit /b 1
)

pause
