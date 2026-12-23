@echo off
if exist sorter.exe (
    sorter.exe
) else (
    echo [ERROR] sorter.exe not found. Run build.bat first.
)
pause