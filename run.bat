@echo off
cd /d "%~dp0"
if not exist build mkdir build

REM DOSBox ka path (agar alag jagah install hai to yahan badlo)
set DOSBOX="C:\Program Files (x86)\DOSBox-0.74-3\DOSBox.exe"
if not exist %DOSBOX% set DOSBOX=dosbox

%DOSBOX% -c "mount c ." -c "c:" -c "cd src" -c "..\tools\masm main.asm,..\build\snake.obj;" -c "..\tools\link ..\build\snake.obj,..\build\snake.exe;" -c "..\build\snake.exe"