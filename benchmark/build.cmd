@echo off
call "%VS2019_ROOT%\VC\Auxiliary\Build\vcvars64.bat"
if errorlevel 1 exit /b 1
cl /nologo /O2 /EHsc /MD /std:c++17 /utf-8 /I "%OPENCV412_ROOT%\include" benchmark.cpp ..\Demo\szpt.cpp /Fe:benchmark.exe /link /LIBPATH:"%OPENCV412_ROOT%\x64\vc16\lib" opencv_world4120.lib


