@echo off
setlocal
call "%VS2019_ROOT%\VC\Auxiliary\Build\vcvars64.bat"
if errorlevel 1 exit /b 1
cd /d "%~dp0validation"
cl /nologo /O2 /MD /EHsc /std:c++17 /utf-8 /DSZPT_USE_DLL /I ..\package /I "%OPENCV455_ROOT%\include" consumer.cpp /Fe:consumer_dll.exe /link /LIBPATH:..\package /LIBPATH:"%OPENCV455_ROOT%\x64\vc15\lib" Dehaze.lib opencv_world455.lib
if errorlevel 1 exit /b 1
cl /nologo /O2 /MD /EHsc /std:c++17 /utf-8 /I ..\package /I "%OPENCV455_ROOT%\include" consumer.cpp /Fe:consumer_static.exe /link /LIBPATH:..\package /LIBPATH:"%OPENCV455_ROOT%\x64\vc15\lib" DehazeStatic.lib opencv_world455.lib
if errorlevel 1 exit /b 1
set "PATH=%~dp0package;%OPENCV455_ROOT%\x64\vc15\bin;%PATH%"
consumer_dll.exe dll_result.png
if errorlevel 1 exit /b 1
consumer_static.exe static_result.png
if errorlevel 1 exit /b 1
dumpbin /dependents ..\package\Dehaze.dll > dependencies.txt
dumpbin /exports ..\package\Dehaze.dll > exports.txt
