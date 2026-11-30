@echo off
setlocal
call "%VS2019_ROOT%\VC\Auxiliary\Build\vcvars64.bat"
if errorlevel 1 exit /b 1
cd /d "%~dp0"
cl /nologo /O2 /MD /EHsc /std:c++17 /utf-8 /I "%OPENCV455_ROOT%\include" percentile_test.cpp ..\..\Demo\szpt.cpp /Fe:percentile_test.exe /link /LIBPATH:"%OPENCV455_ROOT%\x64\vc15\lib" opencv_world455.lib
if errorlevel 1 exit /b 1
set "PATH=%OPENCV455_ROOT%\x64\vc15\bin;%PATH%"
percentile_test.exe

