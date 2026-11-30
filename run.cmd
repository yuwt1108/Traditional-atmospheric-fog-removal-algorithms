@echo off
setlocal
set "PATH=%OPENCV412_ROOT%\x64\vc16\bin;%CUDA_PATH_V11_8%\bin;%PATH%"
if not exist "%~dp0x64\Release\Demo.exe" (
    echo Build Demo.sln with Release x64 first.
    pause
    exit /b 1
)
"%~dp0x64\Release\Demo.exe"
if errorlevel 1 pause

