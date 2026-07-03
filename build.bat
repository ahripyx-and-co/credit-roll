@echo off
cd /d "%~dp0"
echo Cleaning old build...
if exist build rmdir build /s /q
echo Building Raylib Project...
cmake -S . -B build
if %errorlevel% neq 0 (
    echo CMake configuration failed!
    pause
    exit /b 1
)
cmake --build build --config Debug
if %errorlevel% neq 0 (
    echo Build failed!
    pause
    exit /b 1
)
echo.
echo Running application...
.\build\Debug\CreditRoll.exe
pause