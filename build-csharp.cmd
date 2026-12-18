@echo off
setlocal EnableExtensions

for %%i in ("%~dp0.") do set "ROOT=%%~fi"
set "PROJECT=%ROOT%\RL_C#\RL_CSharp.csproj"
set "OUT=%ROOT%\roguelike-csharp.exe"

if not exist "%PROJECT%" (
    echo [build-csharp] project file not found: "%PROJECT%"
    exit /b 1
)

set "DOTNET_EXE="
if exist "%LOCALAPPDATA%\Microsoft\dotnet\dotnet.exe" set "DOTNET_EXE=%LOCALAPPDATA%\Microsoft\dotnet\dotnet.exe"
if not defined DOTNET_EXE if exist "%ProgramFiles%\dotnet\dotnet.exe" set "DOTNET_EXE=%ProgramFiles%\dotnet\dotnet.exe"
if not defined DOTNET_EXE (
    for /f "delims=" %%i in ('where dotnet 2^>nul') do if not defined DOTNET_EXE set "DOTNET_EXE=%%i"
)

if not defined DOTNET_EXE (
    echo [build-csharp] .NET SDK 8 not found.
    echo Install .NET SDK 8 x64: https://dotnet.microsoft.com/download/dotnet/8.0
    exit /b 1
)

"%DOTNET_EXE%" --list-sdks | findstr /r "^8\." >nul
if errorlevel 1 (
    echo [build-csharp] .NET SDK 8 not found at "%DOTNET_EXE%".
    echo Install .NET SDK 8 x64: https://dotnet.microsoft.com/download/dotnet/8.0
    exit /b 1
)

pushd "%ROOT%\RL_C#"
if errorlevel 1 exit /b 1

"%DOTNET_EXE%" publish RL_CSharp.csproj -c Release -r win-x64 --self-contained true -p:PublishSingleFile=true -p:IncludeNativeLibrariesForSelfExtract=true -p:EnableCompressionInSingleFile=true -p:AssemblyName=roguelike-csharp -p:DebugType=None -p:DebugSymbols=false -o "%ROOT%" --nologo
set "BUILD_RESULT=%ERRORLEVEL%"
popd

if not "%BUILD_RESULT%"=="0" (
    echo [build-csharp] publish failed.
    exit /b %BUILD_RESULT%
)
if not exist "%OUT%" (
    echo [build-csharp] executable was not created: "%OUT%"
    exit /b 1
)

echo [build-csharp] OK: "%OUT%"
exit /b 0