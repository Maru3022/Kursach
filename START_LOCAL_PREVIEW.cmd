@echo off
setlocal
cd /d "%~dp0"
where py >nul 2>nul
if %errorlevel%==0 (
    start "" http://127.0.0.1:5500/
    py -m http.server 5500 --directory web
) else (
    where python >nul 2>nul
    if errorlevel 1 (
        echo Python 3 is not installed. Install it or run the server manually.
        pause
        exit /b 1
    )
    start "" http://127.0.0.1:5500/
    python -m http.server 5500 --directory web
)
