# Создание Портативного Windows EXE

## Проблема
Кросс-компиляция на Linux для Windows требует специальных инструментов (MinGW, Qt6 для Windows), которые занимают много времени на установку.

## Решение 1: Использовать GitHub Actions (Рекомендуется)

GitHub Actions может автоматически собрать Windows EXE в облаке. Это самый простой способ!

### Шаг 1: Создайте GitHub репозиторий

```bash
git init
git add .
git commit -m "Initial commit"
git remote add origin https://github.com/YOUR_USERNAME/twitch-bot-cpp.git
git push -u origin main
```

### Шаг 2: Создайте GitHub Actions Workflow

Создайте файл `.github/workflows/build-windows.yml`:

```yaml
name: Build Windows EXE

on:
  push:
    branches: [ main ]
  pull_request:
    branches: [ main ]

jobs:
  build:
    runs-on: windows-latest

    steps:
    - uses: actions/checkout@v3
    
    - name: Install Qt6
      uses: jurplel/install-qt-action@v3
      with:
        version: '6.7.0'
        host: 'windows'
        target: 'desktop'
        arch: 'win64_msvc2022_64'
        modules: 'qtbase qttools'
        cache: 'true'

    - name: Install Dependencies
      run: |
        vcpkg integrate install
        vcpkg install curl:x64-windows-static nlohmann-json:x64-windows-static sqlite3:x64-windows-static

    - name: Create Build Directory
      run: mkdir build

    - name: Configure CMake
      run: |
        cd build
        cmake .. -G "Visual Studio 17 2022" -A x64 -DCMAKE_BUILD_TYPE=Release

    - name: Build
      run: |
        cd build
        cmake --build . --config Release -j 4

    - name: Upload Artifact
      uses: actions/upload-artifact@v3
      with:
        name: twitch-bot-cpp-windows
        path: build/Release/twitch-bot-cpp.exe

    - name: Create Release
      if: startsWith(github.ref, 'refs/tags/')
      uses: actions/create-release@v1
      env:
        GITHUB_TOKEN: ${{ secrets.GITHUB_TOKEN }}
      with:
        tag_name: ${{ github.ref }}
        release_name: Release ${{ github.ref }}
        draft: false
        prerelease: false

    - name: Upload Release Asset
      if: startsWith(github.ref, 'refs/tags/')
      uses: actions/upload-release-asset@v1
      env:
        GITHUB_TOKEN: ${{ secrets.GITHUB_TOKEN }}
      with:
        upload_url: ${{ steps.create_release.outputs.upload_url }}
        asset_path: build/Release/twitch-bot-cpp.exe
        asset_name: twitch-bot-cpp.exe
        asset_content_type: application/octet-stream
```

### Шаг 3: Запустите Build

```bash
git push origin main
```

GitHub Actions автоматически соберёт Windows EXE и загрузит его в Artifacts!

---

## Решение 2: Локальная Сборка на Windows

Если у вас есть доступ к Windows машине:

### Требования:
1. Visual Studio 2019 или 2022 (с C++ support)
2. CMake 3.24+
3. Qt6
4. vcpkg (для зависимостей)

### Шаги:

```powershell
# 1. Клонируйте репозиторий
git clone <repo-url>
cd twitch-bot-cpp

# 2. Запустите скрипт сборки
.\BUILD_WINDOWS_STANDALONE.ps1

# 3. Готовый EXE будет в build\Release\twitch-bot-cpp.exe
```

---

## Решение 3: Использовать Облачный Build Service

### Используйте AppVeyor (бесплатно для публичных репозиториев)

Создайте файл `appveyor.yml`:

```yaml
version: 1.0.{build}

image: Visual Studio 2022

environment:
  QT_PATH: C:\Qt\6.7.0\msvc2022_64

install:
  - git clone https://github.com/Microsoft/vcpkg.git C:\vcpkg
  - cd C:\vcpkg
  - .\bootstrap-vcpkg.bat
  - .\vcpkg install curl:x64-windows-static nlohmann-json:x64-windows-static sqlite3:x64-windows-static

build_script:
  - mkdir build
  - cd build
  - cmake .. -G "Visual Studio 17 2022" -A x64 -DQt6_DIR="%QT_PATH%\lib\cmake\Qt6"
  - cmake --build . --config Release -j 4

artifacts:
  - path: build\Release\twitch-bot-cpp.exe
    name: twitch-bot-cpp.exe
```

---

## Решение 4: Использовать Appveyor + GitHub Integration

1. Зарегистрируйтесь на https://ci.appveyor.com
2. Подключите свой GitHub репозиторий
3. Загрузите `appveyor.yml`
4. Каждый push будет автоматически собирать Windows EXE

---

## Итоговый Результат

После любого из этих решений вы получите:

✅ **twitch-bot-cpp.exe** - полностью портативный исполняемый файл
✅ Размер: ~5-10 MB (с статически слинкованными зависимостями)
✅ Работает на любой Windows 10/11 машине
✅ Без необходимости установки зависимостей
✅ Просто запустите и используйте!

---

## Рекомендуемый Путь

**GitHub Actions** - это самый простой способ:

1. Создайте GitHub репозиторий
2. Скопируйте `.github/workflows/build-windows.yml`
3. Сделайте `git push`
4. GitHub автоматически соберёт EXE
5. Скачайте готовый EXE из Artifacts

Готово! 🎉
