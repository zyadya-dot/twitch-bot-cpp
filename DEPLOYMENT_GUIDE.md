# Deployment Guide - Twitch Bot Control Center (C++)

## Overview

This guide provides instructions for building, packaging, and deploying the Twitch Bot Control Center across different platforms (Linux, macOS, Windows).

---

## Pre-Deployment Checklist

- [ ] All code committed to version control
- [ ] Unit tests passing
- [ ] Integration tests passing
- [ ] Build succeeds on target platform
- [ ] Performance targets met
- [ ] Security audit completed
- [ ] Documentation updated
- [ ] Version number bumped
- [ ] Changelog updated
- [ ] Release notes prepared

---

## Platform-Specific Deployment

### Linux Deployment

#### AppImage Format (Recommended)

**Benefits:**
- Single executable file
- Works on all Linux distributions
- Automatic updates support
- No installation required

**Prerequisites:**
```bash
sudo apt-get install -y \
    qt6-base-dev \
    libcurl4-openssl-dev \
    nlohmann-json3-dev \
    libsqlite3-dev \
    appimagetool
```

**Build Process:**

1. **Create AppDir structure:**
```bash
mkdir -p AppDir/usr/bin
mkdir -p AppDir/usr/lib
mkdir -p AppDir/usr/share/applications
mkdir -p AppDir/usr/share/icons/hicolor/256x256/apps
```

2. **Copy executable and dependencies:**
```bash
cd /home/ubuntu/twitch-bot-cpp/build
cp twitch-bot-cpp ../AppDir/usr/bin/

# Copy Qt libraries
cp /usr/lib/x86_64-linux-gnu/libQt6*.so* ../AppDir/usr/lib/
cp /usr/lib/x86_64-linux-gnu/libcurl.so* ../AppDir/usr/lib/
cp /usr/lib/x86_64-linux-gnu/libsqlite3.so* ../AppDir/usr/lib/
```

3. **Create desktop entry:**
```bash
cat > AppDir/usr/share/applications/twitch-bot.desktop << EOF
[Desktop Entry]
Type=Application
Name=Twitch Bot Control Center
Exec=twitch-bot-cpp
Icon=twitch-bot
Categories=Utility;
EOF
```

4. **Add icon:**
```bash
cp path/to/icon.png AppDir/usr/share/icons/hicolor/256x256/apps/twitch-bot.png
```

5. **Create AppImage:**
```bash
appimagetool AppDir TwitchBot-1.0.0-x86_64.AppImage
chmod +x TwitchBot-1.0.0-x86_64.AppImage
```

6. **Test AppImage:**
```bash
./TwitchBot-1.0.0-x86_64.AppImage
```

#### Debian Package Format

**Create debian package:**

1. **Create package structure:**
```bash
mkdir -p twitch-bot-cpp-1.0.0/DEBIAN
mkdir -p twitch-bot-cpp-1.0.0/usr/bin
mkdir -p twitch-bot-cpp-1.0.0/usr/share/doc/twitch-bot-cpp
```

2. **Create control file:**
```bash
cat > twitch-bot-cpp-1.0.0/DEBIAN/control << EOF
Package: twitch-bot-cpp
Version: 1.0.0
Architecture: amd64
Maintainer: Your Name <your.email@example.com>
Depends: libqt6core6, libqt6gui6, libqt6widgets6, libcurl4, libsqlite3-0
Description: Twitch Bot Control Center
 A native C++ desktop application for controlling Twitch bots
 with music, chat, TTS, and quiz modules.
EOF
```

3. **Copy executable:**
```bash
cp build/twitch-bot-cpp twitch-bot-cpp-1.0.0/usr/bin/
```

4. **Build package:**
```bash
dpkg-deb --build twitch-bot-cpp-1.0.0
```

### macOS Deployment

#### DMG Installer

**Prerequisites:**
```bash
# Install dependencies via Homebrew
brew install qt6 curl sqlite3 nlohmann-json cmake
```

**Build Process:**

1. **Create app bundle:**
```bash
mkdir -p TwitchBot.app/Contents/MacOS
mkdir -p TwitchBot.app/Contents/Resources
mkdir -p TwitchBot.app/Contents/Frameworks
```

2. **Copy executable:**
```bash
cp build/twitch-bot-cpp TwitchBot.app/Contents/MacOS/
```

3. **Create Info.plist:**
```bash
cat > TwitchBot.app/Contents/Info.plist << EOF
<?xml version="1.0" encoding="UTF-8"?>
<!DOCTYPE plist PUBLIC "-//Apple//DTD PLIST 1.0//EN" "http://www.apple.com/DTDs/PropertyList-1.0.dtd">
<plist version="1.0">
<dict>
    <key>CFBundleDevelopmentRegion</key>
    <string>en</string>
    <key>CFBundleExecutable</key>
    <string>twitch-bot-cpp</string>
    <key>CFBundleIdentifier</key>
    <string>com.twitchbot.controlcenter</string>
    <key>CFBundleInfoDictionaryVersion</key>
    <string>6.0</string>
    <key>CFBundleName</key>
    <string>Twitch Bot Control Center</string>
    <key>CFBundlePackageType</key>
    <string>APPL</string>
    <key>CFBundleShortVersionString</key>
    <string>1.0.0</string>
    <key>CFBundleVersion</key>
    <string>1</string>
</dict>
</plist>
EOF
```

4. **Copy frameworks:**
```bash
# Use macdeployqt to copy Qt frameworks
macdeployqt TwitchBot.app -dmg
```

5. **Create DMG:**
```bash
hdiutil create -volname "Twitch Bot" -srcfolder TwitchBot.app -ov -format UDZO TwitchBot.dmg
```

### Windows Deployment

#### NSIS Installer

**Prerequisites:**
- Install NSIS (Nullsoft Scriptable Install System)
- Qt6 binaries for Windows
- Visual C++ redistributables

**Create installer script (twitch-bot.nsi):**

```nsis
!include "MUI2.nsh"

Name "Twitch Bot Control Center"
OutFile "TwitchBot-1.0.0-Setup.exe"
InstallDir "$PROGRAMFILES\TwitchBot"

!insertmacro MUI_PAGE_WELCOME
!insertmacro MUI_PAGE_DIRECTORY
!insertmacro MUI_PAGE_INSTFILES
!insertmacro MUI_PAGE_FINISH

!insertmacro MUI_LANGUAGE "English"

Section "Install"
    SetOutPath "$INSTDIR"
    File "build\Release\twitch-bot-cpp.exe"
    File "build\Release\*.dll"
    
    CreateDirectory "$SMPROGRAMS\Twitch Bot"
    CreateShortCut "$SMPROGRAMS\Twitch Bot\Twitch Bot Control Center.lnk" "$INSTDIR\twitch-bot-cpp.exe"
    CreateShortCut "$DESKTOP\Twitch Bot Control Center.lnk" "$INSTDIR\twitch-bot-cpp.exe"
SectionEnd

Section "Uninstall"
    RMDir /r "$INSTDIR"
    RMDir /r "$SMPROGRAMS\Twitch Bot"
    Delete "$DESKTOP\Twitch Bot Control Center.lnk"
SectionEnd
```

**Build installer:**
```bash
makensis twitch-bot.nsi
```

---

## Release Process

### 1. Version Bumping

Update version in:
- `CMakeLists.txt`: `project(TwitchBotControlCenter VERSION 1.0.1 ...)`
- `src/main.cpp`: `app.setApplicationVersion("1.0.1")`
- `DEPLOYMENT_GUIDE.md`: This file

### 2. Build Release

```bash
cd /home/ubuntu/twitch-bot-cpp
rm -rf build
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build . -j$(nproc)
```

### 3. Create Artifacts

**Linux:**
```bash
# AppImage
appimagetool AppDir TwitchBot-1.0.1-x86_64.AppImage

# Debian package
dpkg-deb --build twitch-bot-cpp-1.0.1
```

**macOS:**
```bash
# DMG
macdeployqt TwitchBot.app -dmg
mv TwitchBot.dmg TwitchBot-1.0.1.dmg
```

**Windows:**
```bash
# NSIS installer
makensis twitch-bot.nsi
```

### 4. Sign Artifacts (Optional)

**Linux:**
```bash
gpg --detach-sign TwitchBot-1.0.1-x86_64.AppImage
```

**macOS:**
```bash
codesign -s - TwitchBot-1.0.1.dmg
```

**Windows:**
```bash
signtool sign /f certificate.pfx /p password TwitchBot-1.0.1-Setup.exe
```

### 5. Create Release Notes

```markdown
# Twitch Bot Control Center v1.0.1

## New Features
- Feature 1
- Feature 2

## Bug Fixes
- Fixed issue 1
- Fixed issue 2

## Improvements
- Performance improvement 1
- UI improvement 1

## Downloads
- [Linux AppImage](link)
- [macOS DMG](link)
- [Windows Installer](link)
```

### 6. Upload to Repository

```bash
# GitHub Release
gh release create v1.0.1 \
    TwitchBot-1.0.1-x86_64.AppImage \
    TwitchBot-1.0.1.dmg \
    TwitchBot-1.0.1-Setup.exe \
    -t "Release v1.0.1" \
    -F RELEASE_NOTES.md

# Or upload to website/CDN
scp TwitchBot-*.* user@server:/var/www/releases/
```

---

## Continuous Integration/Deployment

### GitHub Actions Workflow

Create `.github/workflows/release.yml`:

```yaml
name: Release Build

on:
  push:
    tags:
      - 'v*'

jobs:
  build:
    runs-on: ${{ matrix.os }}
    strategy:
      matrix:
        os: [ubuntu-latest, macos-latest, windows-latest]
    
    steps:
      - uses: actions/checkout@v2
      
      - name: Install dependencies (Ubuntu)
        if: runner.os == 'Linux'
        run: |
          sudo apt-get update
          sudo apt-get install -y qt6-base-dev libcurl4-openssl-dev nlohmann-json3-dev libsqlite3-dev
      
      - name: Install dependencies (macOS)
        if: runner.os == 'macOS'
        run: |
          brew install qt6 curl sqlite3 nlohmann-json
      
      - name: Install dependencies (Windows)
        if: runner.os == 'Windows'
        run: |
          choco install qt6-base curl sqlite nlohmann-json cmake
      
      - name: Build
        run: |
          mkdir build && cd build
          cmake .. -DCMAKE_BUILD_TYPE=Release
          cmake --build . -j$(nproc)
      
      - name: Create artifacts
        run: |
          # Platform-specific packaging
          if [ "$RUNNER_OS" == "Linux" ]; then
            appimagetool AppDir TwitchBot-${{ github.ref }}-x86_64.AppImage
          elif [ "$RUNNER_OS" == "macOS" ]; then
            macdeployqt TwitchBot.app -dmg
            mv TwitchBot.dmg TwitchBot-${{ github.ref }}.dmg
          elif [ "$RUNNER_OS" == "Windows" ]; then
            makensis twitch-bot.nsi
          fi
      
      - name: Upload artifacts
        uses: softprops/action-gh-release@v1
        with:
          files: TwitchBot-*
        env:
          GITHUB_TOKEN: ${{ secrets.GITHUB_TOKEN }}
```

---

## Post-Deployment Verification

### 1. Functionality Testing

- [ ] Application launches without errors
- [ ] All tabs load correctly
- [ ] Music playback works
- [ ] Chat displays messages
- [ ] TTS server starts/stops
- [ ] Quiz loads and runs

### 2. Performance Testing

- [ ] Startup time < 2 seconds
- [ ] UI responsive at 60 FPS
- [ ] Memory usage < 100 MB
- [ ] No memory leaks

### 3. Compatibility Testing

- [ ] Runs on target OS versions
- [ ] Works with different screen resolutions
- [ ] Handles different input methods
- [ ] Supports different languages/locales

### 4. Security Testing

- [ ] No credentials exposed in logs
- [ ] API keys protected
- [ ] Database encrypted
- [ ] Input validation working

---

## Rollback Procedure

If deployment fails:

1. **Stop application:**
```bash
killall twitch-bot-cpp
```

2. **Restore previous version:**
```bash
# From backup or version control
git checkout v1.0.0
cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
make
./twitch-bot-cpp
```

3. **Verify rollback:**
- Test all functionality
- Check logs for errors
- Confirm data integrity

4. **Investigate failure:**
- Review build logs
- Check system compatibility
- Test on clean environment

---

## Monitoring & Updates

### Automatic Updates

Implement update checker in application:

```cpp
void MainWindow::checkForUpdates() {
    // Check version from server
    // Download new version if available
    // Prompt user to install
    // Restart application
}
```

### User Feedback

- Collect crash reports
- Monitor performance metrics
- Track feature usage
- Gather user feedback

### Maintenance Schedule

- Weekly: Monitor logs and errors
- Monthly: Performance analysis
- Quarterly: Security audit
- Annually: Major version release

---

## Troubleshooting Deployment Issues

| Issue | Solution |
|-------|----------|
| AppImage won't run | Check file permissions: `chmod +x` |
| Missing dependencies | Install required libraries |
| Slow startup | Profile and optimize code |
| High memory usage | Check for memory leaks |
| Crashes on startup | Review logs, check compatibility |
| UI rendering issues | Update graphics drivers |

---

## Support Resources

- **Documentation**: See `BUILD_INSTRUCTIONS.md`
- **Architecture**: See `ARCHITECTURE.md`
- **Integration**: See `GUI_INTEGRATION_GUIDE.md`
- **Issues**: Create GitHub issue with details
- **Discussions**: Use GitHub Discussions

---

## License

Proprietary - Twitch Bot Control Center  
All rights reserved © 2026

---

**Last Updated:** May 5, 2026  
**Next Review:** May 19, 2026
