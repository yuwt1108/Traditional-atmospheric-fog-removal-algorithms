@echo off
setlocal
set "MSBUILD=%VS2019_ROOT%\MSBuild\Current\Bin\MSBuild.exe"
"%MSBUILD%" "%~dp0Dehaze.vcxproj" /p:Configuration=Release /p:Platform=x64 /v:minimal /nologo
if errorlevel 1 exit /b 1
"%MSBUILD%" "%~dp0Dehaze.vcxproj" /p:Configuration=Static /p:Platform=x64 /v:minimal /nologo
if errorlevel 1 exit /b 1
copy /y "%~dp0..\Demo\szpt.h" "%~dp0package\szpt.h" >nul
