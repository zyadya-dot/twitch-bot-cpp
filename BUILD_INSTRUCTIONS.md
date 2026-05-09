# Build Instructions for Twitch Bot Control Center (C++)

## System Requirements

- **OS**: Linux (Ubuntu 20.04+), macOS 10.15+, or Windows 10+
- **Compiler**: GCC 9+ or Clang 10+
- **CMake**: 3.24 or later
- **Qt 6**: 6.2 or later
- **Dependencies**:
  - libcurl 7.70+
  - SQLite3 3.31+
  - nlohmann/json 3.9+

## Installation on Ubuntu 22.04

### 1. Install Build Tools

```bash
sudo apt-get update
sudo apt-get install -y \
    cmake \
    build-essential \
    git \
    pkg-config
```

### 2. Install Qt 6

```bash
sudo apt-get install -y \
    qt6-base-dev \
    qt6-tools-dev \
    libqt6core6 \
    libqt6gui6 \
    libqt6widgets6 \
    libqt6network6 \
    libqt6sql6 \
    libqt6websockets6 \
    libqt6concurrent6
```

### 3. Install Dependencies

```bash
sudo apt-get install -y \
    libcurl4-openssl-dev \
    nlohmann-json3-dev \
    sqlite3 \
    libsqlite3-dev
```

## Building the Project

### 1. Clone/Navigate to Project

```bash
cd /home/ubuntu/twitch-bot-cpp
```

### 2. Create Build Directory

```bash
mkdir -p build
cd build
```

### 3. Configure with CMake

```bash
# For Release build (optimized)
cmake .. -DCMAKE_BUILD_TYPE=Release

# For Debug build (with debugging symbols)
cmake .. -DCMAKE_BUILD_TYPE=Debug
```

### 4. Build the Application

```bash
# Using make
make -j$(nproc)

# Or using cmake
cmake --build . --config Release -j$(nproc)
```

### 5. Run the Application

```bash
# From build directory
./twitch-bot-cpp

# Or install first
sudo make install
twitch-bot-cpp
```

## Build Output

- **Executable**: `build/twitch-bot-cpp`
- **Log File**: `twitch_bot.log` (in working directory)
- **Database**: `twitch_bot.db` (in working directory)

## Troubleshooting

### CMake Not Found

```bash
sudo apt-get install cmake
```

### Qt6 Not Found

```bash
# Check Qt installation
qmake --version

# If not found, install Qt6
sudo apt-get install qt6-base-dev qt6-tools-dev

# Set Qt path if needed
export Qt6_DIR=/usr/lib/cmake/Qt6
```

### CURL Not Found

```bash
sudo apt-get install libcurl4-openssl-dev
```

### nlohmann/json Not Found

```bash
# Option 1: Install from package
sudo apt-get install nlohmann-json3-dev

# Option 2: Download header-only library
cd /usr/local/include
sudo curl -o json.hpp https://github.com/nlohmann/json/releases/download/v3.11.2/json.hpp
```

### SQLite3 Not Found

```bash
sudo apt-get install sqlite3 libsqlite3-dev
```

## Advanced Build Options

### Cross-Compilation for macOS

```bash
cmake .. \
    -DCMAKE_BUILD_TYPE=Release \
    -DCMAKE_OSX_ARCHITECTURES="arm64;x86_64" \
    -DCMAKE_OSX_DEPLOYMENT_TARGET=10.15
make
```

### Cross-Compilation for Windows

```bash
cmake .. \
    -DCMAKE_BUILD_TYPE=Release \
    -DCMAKE_TOOLCHAIN_FILE=/path/to/mingw-toolchain.cmake
make
```

### Static Linking

```bash
cmake .. \
    -DCMAKE_BUILD_TYPE=Release \
    -DBUILD_SHARED_LIBS=OFF
make
```

## Deployment

### Linux AppImage

1. Install linuxdeployqt:
```bash
wget https://github.com/probonopd/linuxdeployqt/releases/download/continuous/linuxdeployqt-continuous-x86_64.AppImage
chmod +x linuxdeployqt-continuous-x86_64.AppImage
```

2. Create AppImage:
```bash
./linuxdeployqt-continuous-x86_64.AppImage ./twitch-bot-cpp -appimage
```

### macOS DMG

```bash
# Create app bundle
mkdir -p TwitchBot.app/Contents/MacOS
mkdir -p TwitchBot.app/Contents/Resources
cp twitch-bot-cpp TwitchBot.app/Contents/MacOS/

# Create DMG
hdiutil create -volname "Twitch Bot" -srcfolder TwitchBot.app -ov -format UDZO TwitchBot.dmg
```

### Windows Installer

Use NSIS or WiX to create installer from built executable.

## Development Workflow

### Incremental Build

```bash
cd build
cmake --build . --config Debug
```

### Clean Build

```bash
cd build
cmake --build . --target clean
cmake --build . --config Release
```

### Run Tests

```bash
cd build
ctest --verbose
```

### Code Analysis

```bash
# Static analysis with clang-tidy
cmake .. -DCMAKE_CXX_CLANG_TIDY="clang-tidy;-checks=*"

# Or run separately
clang-tidy src/**/*.cpp -- -I include
```

## Performance Optimization

### Compiler Flags

```bash
cmake .. \
    -DCMAKE_BUILD_TYPE=Release \
    -DCMAKE_CXX_FLAGS="-O3 -march=native -flto"
```

### Link-Time Optimization

```bash
cmake .. \
    -DCMAKE_BUILD_TYPE=Release \
    -DCMAKE_INTERPROCEDURAL_OPTIMIZATION=ON
```

## Debugging

### Debug Build

```bash
cmake .. -DCMAKE_BUILD_TYPE=Debug
make
gdb ./twitch-bot-cpp
```

### Debug with Qt Creator

1. Open CMakeLists.txt in Qt Creator
2. Configure project
3. Build and run with debugger

### Debug with VS Code

1. Install C++ extension
2. Create `.vscode/launch.json`:
```json
{
    "version": "0.2.0",
    "configurations": [
        {
            "name": "Debug",
            "type": "cppdbg",
            "request": "launch",
            "program": "${workspaceFolder}/build/twitch-bot-cpp",
            "args": [],
            "stopAtEntry": false,
            "cwd": "${workspaceFolder}",
            "environment": [],
            "externalConsole": false,
            "MIMode": "gdb",
            "setupCommands": [
                {
                    "description": "Enable pretty-printing for gdb",
                    "text": "-enable-pretty-printing",
                    "ignoreFailures": true
                }
            ],
            "preLaunchTask": "build",
            "miDebuggerPath": "/usr/bin/gdb"
        }
    ]
}
```

## Continuous Integration

### GitHub Actions Example

```yaml
name: Build

on: [push, pull_request]

jobs:
  build:
    runs-on: ubuntu-latest
    steps:
      - uses: actions/checkout@v2
      
      - name: Install dependencies
        run: |
          sudo apt-get update
          sudo apt-get install -y qt6-base-dev libcurl4-openssl-dev nlohmann-json3-dev sqlite3 libsqlite3-dev
      
      - name: Build
        run: |
          mkdir build && cd build
          cmake .. -DCMAKE_BUILD_TYPE=Release
          make -j$(nproc)
      
      - name: Test
        run: cd build && ctest --verbose
```

## Troubleshooting Build Issues

| Issue | Solution |
|-------|----------|
| "Qt6 not found" | Install qt6-base-dev or set Qt6_DIR environment variable |
| "libcurl not found" | Install libcurl4-openssl-dev |
| "json.hpp not found" | Install nlohmann-json3-dev or download header |
| "sqlite3 not found" | Install libsqlite3-dev |
| "Permission denied" | Use `sudo` for installation commands |
| "Out of memory" | Reduce parallel build jobs: `make -j2` |

## Support

For build issues, check:
1. CMakeLists.txt for configuration
2. System package manager for missing dependencies
3. Qt documentation: https://doc.qt.io/
4. CMake documentation: https://cmake.org/documentation/
