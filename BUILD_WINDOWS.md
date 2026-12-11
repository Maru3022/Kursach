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
- Visual Studio 2022 с компонентом **Desktop development with C++**.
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

Если команда `cmake` не находит Qt, проверь, что установлен именно Qt Kit для MSVC 2022 x64 и что Qt доступен в окружении текущего терминала. Версия Qt и архитектура компилятора должны совпадать.

## Как устроен репозиторий

Открывай и собирай именно корень клонированного репозитория — каталог, в котором находятся `CMakeLists.txt`, `src/` и `web/`. Не заходи в одноимённую вложенную папку: в текущей структуре её нет.

Для просмотра только веб-интерфейса без Qt можно запустить `START_LOCAL_PREVIEW.cmd` из корня репозитория.
