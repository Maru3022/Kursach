# Сборка и запуск TicTacToe в Windows

## Скачать готовую программу

После успешного запуска workflow **Windows desktop build**:

1. Открой вкладку **Actions** репозитория.
2. Выбери последний успешный запуск **Windows desktop build**.
3. Внизу страницы в разделе **Artifacts** скачай `TicTacToe-Windows-x64`.
4. Распакуй ZIP в любую папку.
5. Запусти `TicTacToe.exe`.

В ZIP лежат непосредственно файлы приложения. Дополнительной папки `Kursach/Kursach` или `Kursach-main/Kursach` внутри архива нет. Не нужно создавать папку с тем же именем вручную перед распаковкой.

Артефакты Actions хранятся 30 дней. Для постоянной загрузки можно создать Git-тег вида `v1.0.0`: workflow соберёт приложение и прикрепит ZIP к GitHub Release.

## Что входит в архив

- `TicTacToe.exe` — приложение.
- `web/` — HTML/CSS/JavaScript интерфейс.
- Qt runtime DLL и плагины.
- Ресурсы Qt WebEngine, необходимые для отображения интерфейса.
- `README.md` и этот файл.

Поэтому нельзя переносить на другой компьютер только один EXE-файл: запускайте EXE из распакованной папки, сохраняя рядом остальные файлы.

## Собрать самостоятельно

### Требования

- Windows 10/11 x64.
- Visual Studio 2022 или Visual Studio 2022 Build Tools с компонентом **Desktop development with C++**.
- Qt 6.8.3 для MSVC 2022 64-bit с модулями Qt WebEngine и Qt WebChannel.
- CMake 3.21 или новее.

### Сборка через PowerShell

Открой PowerShell в корне репозитория:

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release
cmake --install build --config Release --prefix package
windeployqt --release --compiler-runtime --dir package package\TicTacToe.exe
```

После этого запускай `package\TicTacToe.exe`. В каталоге `package` должны находиться EXE, папка `web`, Qt DLL, плагины и ресурсы WebEngine.

### Настройка CLion

Проект использует `Qt6::WebEngineWidgets`. На Windows Qt WebEngine не собирается с MinGW, поэтому **не выбирай в CLion компилятор GNU g++ / MinGW**. Используй MSVC 2022 x64.

1. Установи Visual Studio 2022 или Build Tools с компонентом **Desktop development with C++**.
2. В Qt Online Installer установи Qt 6.8.3 → **MSVC 2022 64-bit**, а также Qt WebEngine и Qt WebChannel.
3. В CLion открой **Settings → Build, Execution, Deployment → Toolchains** и добавь/выбери Visual Studio toolchain. Проверь, что C++ Compiler — `cl.exe`, а не `g++.exe`.
4. В **Settings → Build, Execution, Deployment → CMake** выбери этот MSVC toolchain и создай новый профиль, например Debug-MSVC. Для него задай отдельный каталог сборки `cmake-build-msvc-debug`.
5. В поле **CMake options** укажи путь к установленному Qt Kit. Для стандартного пути это:

```text
-DCMAKE_PREFIX_PATH=C:/Qt/6.8.3/msvc2022_64
```

Если Qt установлен в другом каталоге, замени путь на фактический. Альтернативно можно указать точную папку конфигурации:

```text
-DQt6_DIR=C:/Qt/6.8.3/msvc2022_64/lib/cmake/Qt6
```

6. Перезагрузи CMake-профиль и собери проект.

Важно: не используй прежний каталог `cmake-build-debug`, в котором CMake уже закешировал MinGW-компилятор. Новый каталог сборки нужен, чтобы CMake заново определил MSVC.

Ошибка `Could not find Qt6Config.cmake` означает, что CMake не видит установленный Qt Kit. Указание `CMAKE_PREFIX_PATH` исправляет поиск Qt, но не делает MinGW совместимым с Qt WebEngine.

## Как устроен репозиторий

Открывай и собирай именно корень клонированного репозитория — каталог, в котором находятся `CMakeLists.txt`, `src/` и `web/`. Не заходи в одноимённую вложенную папку: в текущей структуре её нет.

Для просмотра только веб-интерфейса без Qt можно запустить `START_LOCAL_PREVIEW.cmd` из корня репозитория.
