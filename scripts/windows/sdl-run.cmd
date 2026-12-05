@echo off
setlocal EnableDelayedExpansion
cd /d "%~dp0..\.."

set "ROOT_DIR=%CD%"
set "CONFIG=%~1"
if "%CONFIG%"=="" set "CONFIG=Release"

set "BUILD_DIR=%ROOT_DIR%\build_sdl"
set "EXE_PATH=%BUILD_DIR%\%CONFIG%\guikit_showroom_sdl.exe"
if not exist "%EXE_PATH%" if exist "%BUILD_DIR%\guikit_showroom_sdl.exe" set "EXE_PATH=%BUILD_DIR%\guikit_showroom_sdl.exe"

if not exist "%EXE_PATH%" (
    echo [guikit] guikit_showroom_sdl.exe not found. Building %CONFIG% ^(SDL3 + ThorVG + FreeType^) first...
    call "%~dp0sdl-build.cmd" "%CONFIG%"
    if errorlevel 1 exit /b 1
    set "EXE_PATH=%BUILD_DIR%\%CONFIG%\guikit_showroom_sdl.exe"
    if not exist "!EXE_PATH!" if exist "%BUILD_DIR%\guikit_showroom_sdl.exe" set "EXE_PATH=%BUILD_DIR%\guikit_showroom_sdl.exe"
)

if not exist "%EXE_PATH%" (
    echo [ERROR] Build failed, guikit_showroom_sdl.exe not found.
    exit /b 1
)

echo [guikit] Launching GuiKit Showroom (SDL3 + ThorVG) ^(SDL3 + ThorVG + FreeType^): "%EXE_PATH%"
"%EXE_PATH%"
set "EXIT_CODE=%ERRORLEVEL%"
endlocal & exit /b %EXIT_CODE%
