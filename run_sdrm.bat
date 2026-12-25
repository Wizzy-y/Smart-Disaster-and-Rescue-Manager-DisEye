@echo off
title SDRM v2.5 + DisEye AI
cd /d "%~dp0"

:: Close any locked previous run automatically
taskkill /F /IM disaster.exe >nul 2>&1

:: Safe TEMP path (works on your PC and university lab PCs too)
if exist "E:\WORKS" (
    set "TEMP=E:\WORKS"
    set "TMP=E:\WORKS"
) else (
    if not exist "%~dp0_tmp" mkdir "%~dp0_tmp"
    set "TEMP=%~dp0_tmp"
    set "TMP=%~dp0_tmp"
)

echo Compiling SDRM v2.5 + DisEye AI...
gcc -pipe main.c -o disaster.exe
if %errorlevel% neq 0 (
    echo.
    echo [ERROR] Compilation failed! Fix the error above and try again.
    pause
    exit /b 1
)

cls
disaster.exe
pause