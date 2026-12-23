@echo off
echo === Building FileSorter ===
g++ -std=c++17 -O2 src\main.cpp -o sorter.exe
if %errorlevel% neq 0 (
    echo [ERROR] Build failed.
    pause
    exit /b 1
)
echo [OK] sorter.exe is ready.
pause