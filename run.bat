@echo off
chcp 65001 > nul
cls
echo ===================================================
echo     Starting Dino Runner Console (C++17 Engine)
echo ===================================================
echo.

if exist "dinosaurio.exe" (
    dinosaurio.exe
    exit /b 0
)

where g++ >nul 2>nul
if %errorlevel% neq 0 (
    if exist "C:\msys64\ucrt64\bin\g++.exe" (
        set PATH=C:\msys64\ucrt64\bin;%PATH%
    ) else if exist "C:\msys64\mingw64\bin\g++.exe" (
        set PATH=C:\msys64\mingw64\bin;%PATH%
    ) else if exist "C:\MinGW\bin\g++.exe" (
        set PATH=C:\MinGW\bin;%PATH%
    )
)

echo Compiling main.cpp...
g++ -std=c++17 -O2 main.cpp -o dinosaurio.exe -lgdi32
if %errorlevel% neq 0 (
    echo [ERROR] Native compiler not found. Launching portable PowerShell runner...
    powershell -ExecutionPolicy Bypass -File play.ps1
    exit /b 0
)

dinosaurio.exe
