@echo off
cd /d "%~dp0"
if not exist build mkdir build

set DOSBOX="C:\Program Files (x86)\DOSBox-0.74-3\DOSBox.exe"

cd src
..\tools\jwasm.exe -mz -nologo -Fo..\build\snake.exe main.asm
if errorlevel 1 (
    echo.
    echo ===== BUILD FAILED, upar errors dekho =====
    pause
    exit /b 1
)
cd ..

%DOSBOX% -c "mount c ." -c "c:" -c "build\snake.exe"