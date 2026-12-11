# Сборка и запуск TicTacToe в Windows

## Требования

- Windows 10/11 x64.
- Visual Studio 2022 или Build Tools с компонентом **Desktop development with C++**.
- Qt 6.8.3 для MSVC 2022 64-bit с модулями Qt WebEngine, Qt WebChannel и Qt Widgets.
- CMake 3.21 или новее.

На Windows Qt WebEngine требует MSVC. Не используй MinGW/GCC для этой сборки.

## Сборка Release и подготовка переносимой папки

Открой PowerShell в корне репозитория. Укажи фактический путь к Qt Kit в переменной `$qtKit`, затем выполни:

```powershell
$ErrorActionPreference = "Stop"

$qtKit = "$env:LOCALAPPDATA\Qt\6.8.3\msvc2022_64"
$build = "build-release"
$package = "package"

if (!(Test-Path "$qtKit\lib\cmake\Qt6\Qt6Config.cmake")) {
    throw "Qt 6 MSVC Kit не найден: $qtKit"
}

cmake -S . -B $build -G "Visual Studio 17 2022" -A x64 "-DCMAKE_PREFIX_PATH=$qtKit"
if ($LASTEXITCODE -ne 0) { throw "CMake configure failed" }

cmake --build $build --config Release --parallel
if ($LASTEXITCODE -ne 0) { throw "Build failed" }

cmake --install $build --config Release --prefix $package
if ($LASTEXITCODE -ne 0) { throw "Install failed" }

& "$qtKit\bin\windeployqt.exe" --release --compiler-runtime --dir $package "$package\TicTacToe.exe"
if ($LASTEXITCODE -ne 0) { throw "windeployqt failed" }

if (!(Test-Path "$package\web\index.html")) {
    throw "Не найдена папка web рядом с приложением"
}

Write-Host "Готовая переносимая папка: $package"
```

Запусти `package\TicTacToe.exe`. Для переноса на другой компьютер скопируй всю папку `package`, а не только EXE. В ней должны оставаться Qt DLL, плагины, ресурсы Qt WebEngine и папка `web`.

Чтобы получить ZIP-архив из подготовленной папки:

```powershell
Compress-Archive -Path "package\*" -DestinationPath "TicTacToe-Windows-x64.zip" -Force
```

## Настройка CLion

1. Установи Visual Studio 2022 Build Tools с компонентом **Desktop development with C++**.
2. Установи Qt 6.8.3 → **MSVC 2022 64-bit**, включая Qt WebEngine и Qt WebChannel.
3. В **Settings → Build, Execution, Deployment → Toolchains** выбери Visual Studio toolchain и проверь, что C++ Compiler — `cl.exe`.
4. В настройках CMake создай отдельный профиль с отдельной папкой сборки, например `cmake-build-msvc`.
5. В CMake options укажи путь к Qt Kit:

```text
-DCMAKE_PREFIX_PATH=C:/Users/<user>/AppData/Local/Qt/6.8.3/msvc2022_64
```

Не используй старый каталог сборки, в котором CMake уже закешировал MinGW-компилятор.

## Локальный веб-предпросмотр

Для проверки только HTML/CSS/JavaScript интерфейса без настольного C++-приложения запусти `START_LOCAL_PREVIEW.cmd` или выполни:

```powershell
py -m http.server 5500 --directory web
```

Открой http://127.0.0.1:5500/. Этот режим использует браузерную JavaScript-реализацию игровой логики.
