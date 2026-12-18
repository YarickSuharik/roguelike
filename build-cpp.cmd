@echo off
setlocal EnableExtensions EnableDelayedExpansion

for %%i in ("%~dp0.") do set "ROOT=%%~fi"
set "SRC=%ROOT%\RL_C++"
set "OUT=%ROOT%\roguelike-cpp.exe"
set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"

if not exist "%SRC%\Main.cpp" (
    echo [build-cpp] project sources not found: "%SRC%"
    exit /b 1
)

set "CL_READY="
where cl >nul 2>nul && set "CL_READY=1"

if not defined CL_READY (
    if not exist "!VSWHERE!" (
        echo [build-cpp] Visual Studio Build Tools not found.
        echo Install "Build Tools for Visual Studio 2022" with the "Desktop development with C++" workload.
        exit /b 1
    )

    set "VSPATH="
    for /f "usebackq tokens=*" %%i in (`"!VSWHERE!" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "VSPATH=%%i"

    if not defined VSPATH (
        echo [build-cpp] MSVC x64 toolset not found.
        echo Install the "Desktop development with C++" workload in Visual Studio Build Tools.
        exit /b 1
    )

    call "!VSPATH!\Common7\Tools\VsDevCmd.bat" -arch=x64 -host_arch=x64 -no_logo
    if errorlevel 1 (
        echo [build-cpp] VsDevCmd.bat failed: "!VSPATH!"
        exit /b 1
    )
)

pushd "%SRC%"
if errorlevel 1 exit /b 1

cl /nologo /EHsc /std:c++20 /MT /O2 /utf-8 *.cpp /Fe:"%OUT%"
set "BUILD_RESULT=%ERRORLEVEL%"
popd

if not "%BUILD_RESULT%"=="0" (
    echo [build-cpp] compilation failed.
    exit /b %BUILD_RESULT%
)
if not exist "%OUT%" (
    echo [build-cpp] executable was not created: "%OUT%"
    exit /b 1
)

echo [build-cpp] OK: "%OUT%"
exit /b 0