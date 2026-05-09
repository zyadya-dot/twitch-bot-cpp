#!/bin/bash

# Twitch Bot Control Center - Quick Start Build Script
# Этот скрипт автоматически установит все зависимости и соберёт приложение

set -e

echo "=========================================="
echo "Twitch Bot Control Center - Quick Start"
echo "=========================================="
echo ""

# Detect OS
if [[ "$OSTYPE" == "linux-gnu"* ]]; then
    OS="linux"
    echo "✓ Detected Linux"
elif [[ "$OSTYPE" == "darwin"* ]]; then
    OS="macos"
    echo "✓ Detected macOS"
elif [[ "$OSTYPE" == "msys" ]] || [[ "$OSTYPE" == "cygwin" ]]; then
    OS="windows"
    echo "✓ Detected Windows"
else
    echo "✗ Unsupported OS: $OSTYPE"
    exit 1
fi

echo ""
echo "========== INSTALLING DEPENDENCIES =========="
echo ""

if [ "$OS" = "linux" ]; then
    echo "Installing dependencies for Linux..."
    
    # Check if apt-get is available
    if command -v apt-get &> /dev/null; then
        echo "Using apt-get to install packages..."
        sudo apt-get update
        sudo apt-get install -y \
            cmake \
            build-essential \
            git \
            pkg-config \
            qt6-base-dev \
            qt6-tools-dev \
            libqt6core6 \
            libqt6gui6 \
            libqt6widgets6 \
            libqt6network6 \
            libqt6sql6 \
            libcurl4-openssl-dev \
            nlohmann-json3-dev \
            sqlite3 \
            libsqlite3-dev
        echo "✓ Dependencies installed"
    else
        echo "✗ apt-get not found. Please install dependencies manually:"
        echo "  - cmake"
        echo "  - build-essential"
        echo "  - qt6-base-dev"
        echo "  - libcurl4-openssl-dev"
        echo "  - nlohmann-json3-dev"
        echo "  - libsqlite3-dev"
        exit 1
    fi

elif [ "$OS" = "macos" ]; then
    echo "Installing dependencies for macOS..."
    
    if command -v brew &> /dev/null; then
        echo "Using Homebrew to install packages..."
        brew install cmake qt6 curl sqlite3 nlohmann-json
        echo "✓ Dependencies installed"
    else
        echo "✗ Homebrew not found. Please install Homebrew first:"
        echo "  /bin/bash -c \"\$(curl -fsSL https://raw.githubusercontent.com/Homebrew/install/HEAD/install.sh)\""
        exit 1
    fi

elif [ "$OS" = "windows" ]; then
    echo "Windows detected. Please install dependencies manually:"
    echo "  1. Install Visual Studio 2019 or later with C++ support"
    echo "  2. Install CMake from https://cmake.org/download/"
    echo "  3. Install Qt6 from https://www.qt.io/download"
    echo "  4. Install vcpkg and install: vcpkg install curl nlohmann-json sqlite3"
    echo ""
    echo "After installing, run: cmake .. -DCMAKE_BUILD_TYPE=Release"
fi

echo ""
echo "========== BUILDING PROJECT =========="
echo ""

# Create build directory
if [ -d "build" ]; then
    echo "Removing old build directory..."
    rm -rf build
fi

mkdir -p build
cd build

echo "Running CMake..."
if [ "$OS" = "macos" ]; then
    cmake .. -DCMAKE_BUILD_TYPE=Release -DCMAKE_OSX_ARCHITECTURES="arm64;x86_64"
else
    cmake .. -DCMAKE_BUILD_TYPE=Release
fi

echo "Building project..."
if [ "$OS" = "windows" ]; then
    cmake --build . --config Release -j$(nproc)
else
    make -j$(nproc)
fi

echo ""
echo "========== BUILD COMPLETE =========="
echo ""

if [ "$OS" = "linux" ]; then
    echo "✓ Build successful!"
    echo ""
    echo "To run the application:"
    echo "  ./twitch-bot-cpp"
    echo ""
    echo "To install system-wide:"
    echo "  sudo make install"
    
elif [ "$OS" = "macos" ]; then
    echo "✓ Build successful!"
    echo ""
    echo "To run the application:"
    echo "  ./twitch-bot-cpp"
    echo ""
    echo "To create DMG installer:"
    echo "  macdeployqt twitch-bot-cpp -dmg"
    
elif [ "$OS" = "windows" ]; then
    echo "✓ Build successful!"
    echo ""
    echo "To run the application:"
    echo "  twitch-bot-cpp.exe"
fi

echo ""
echo "For more information, see:"
echo "  - README.md"
echo "  - BUILD_INSTRUCTIONS.md"
echo "  - GUI_INTEGRATION_GUIDE.md"
echo ""
