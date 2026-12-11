@echo off
setlocal
cd /d "%~dp0"

where py >nul 2>nul
if %errorlevel%==0 (
    start "TicTacToe preview server" /D "%~dp0" cmd /k py -m http.server 5500 --directory web
) else (
    where python >nul 2>nul
    if errorlevel 1 (
        echo Python 3 is not installed. Install it or run the server manually.
        pause
        exit /b 1
    )
    start "TicTacToe preview server" /D "%~dp0" cmd /k python -m http.server 5500 --directory web
)

timeout /t 1 >nul
start "" http://127.0.0.1:5500/
