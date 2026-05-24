@echo off
cd /d "%~dp0"
echo Compiling Deep Pulse...
g++ "Deep Pulse v1_fixed.cpp" -o deeppulse.exe
if %errorlevel% == 0 (
    echo Running Deep Pulse...
    deeppulse.exe
) else (
    echo Compile failed. Install MinGW g++ and add to PATH.
)
pause
