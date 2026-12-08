@echo off
setlocal
cd /d "%~dp0"

where cl >nul 2>nul && goto :build
set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if exist "%VSWHERE%" (
    for /f "usebackq delims=" %%i in (`"%VSWHERE%" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "VS=%%i"
)
if not defined VS (
    for /d %%y in ("%ProgramFiles%\Microsoft Visual Studio\*") do (
        for /d %%e in ("%%y\*") do (
            if exist "%%e\VC\Auxiliary\Build\vcvars64.bat" set "VS=%%e"
        )
    )
)
if not defined VS (
    echo MSVC not found - install Visual Studio with the "Desktop development with C++" workload
    exit /b 1
)
call "%VS%\VC\Auxiliary\Build\vcvars64.bat" >nul 2>nul || exit /b 1

:build
if not exist build mkdir build
rc /nologo /fo build\ghostpad.res src\ghostpad.rc || exit /b 1
cl /nologo /std:c++20 /O1 /Os /MT /GR- /EHsc /utf-8 /W4 /WX /DUNICODE /D_UNICODE ^
   /Fobuild\ src\ghostpad.cpp build\ghostpad.res ^
   /link /SUBSYSTEM:WINDOWS /OPT:REF /OPT:ICF /MANIFEST:EMBED ^
   kernel32.lib user32.lib gdi32.lib shell32.lib advapi32.lib ole32.lib d2d1.lib dwrite.lib ^
   /OUT:build\ghostpad.exe
exit /b %ERRORLEVEL%
