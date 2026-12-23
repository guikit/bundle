@echo off
setlocal EnableDelayedExpansion
cd /d "%~dp0..\.."

set "ROOT_DIR=%CD%"
set "ARCH=x86_64"
set "APP=showroom"
set "CONFIG=Release"
set "EXTRA_ARGS="

:parse_args
if "%~1"=="" goto args_done
if /I "%~1"=="-h" goto show_help
if /I "%~1"=="--help" goto show_help
if "%~1"=="/?" goto show_help
if /I "%~1"=="x86_64" (
    set "ARCH=x86_64"
    shift
    goto parse_args
)
if /I "%~1"=="aarch64" (
    set "ARCH=aarch64"
    shift
    goto parse_args
)
if /I "%~1"=="arm64" (
    set "ARCH=aarch64"
    shift
    goto parse_args
)
if /I "%~1"=="riscv64" (
    set "ARCH=riscv64"
    shift
    goto parse_args
)
if /I "%~1"=="rv64" (
    set "ARCH=riscv64"
    shift
    goto parse_args
)
if /I "%~1"=="loongarch64" (
    set "ARCH=loongarch64"
    shift
    goto parse_args
)
if /I "%~1"=="la64" (
    set "ARCH=loongarch64"
    shift
    goto parse_args
)
if /I "%~1"=="showroom" (
    set "APP=showroom"
    shift
    goto parse_args
)
if /I "%~1"=="live" (
    set "APP=live"
    shift
    goto parse_args
)
if /I "%~1"=="selftest" (
    set "APP=selftest"
    shift
    goto parse_args
)
if /I "%~1"=="Release" (
    set "CONFIG=Release"
    shift
    goto parse_args
)
if /I "%~1"=="Debug" (
    set "CONFIG=Debug"
    shift
    goto parse_args
)
if /I "%~1"=="--headless" (
    set "EXTRA_ARGS=!EXTRA_ARGS! -Display none"
    shift
    goto parse_args
)
set "EXTRA_ARGS=!EXTRA_ARGS! %1"
shift
goto parse_args

:show_help
echo Usage: %~nx0 [x86_64^|aarch64^|arm64^|riscv64^|rv64^|loongarch64^|la64] [showroom^|live^|selftest] [Release^|Debug] [--headless] [extra QEMU script args...]
echo Defaults: x86_64 showroom Release
exit /b 0

:args_done
set "BUILD_DIR=%ROOT_DIR%\build_bare_%ARCH%"
call :resolve_artifact

if not exist "!ARTIFACT_PATH!" (
    echo [guikit] Artifact not found: "!ARTIFACT_PATH!"
    echo [guikit] Building %ARCH% %APP% %CONFIG% first...
    call "%~dp0qemu-build.cmd" %ARCH% %APP% %CONFIG%
    if errorlevel 1 exit /b 1
    call :resolve_artifact
)

if not exist "!ARTIFACT_PATH!" (
    echo [ERROR] Build completed, but artifact was not found: "!ARTIFACT_PATH!"
    exit /b 1
)

echo [guikit] Launching GuiKit Bare ^(%ARCH%, %APP%^)...
powershell -NoProfile -ExecutionPolicy Bypass -File "%ROOT_DIR%\bare\scripts\run_qemu_gui.ps1" -Arch %ARCH% -App %APP% -BuildDir "%BUILD_DIR%"!EXTRA_ARGS!
set "EXIT_CODE=%ERRORLEVEL%"
endlocal & exit /b %EXIT_CODE%

:resolve_artifact
if /I "%ARCH%"=="x86_64" (
    if /I "%APP%"=="showroom" set "ARTIFACT_PATH=%BUILD_DIR%\showroom\guikit_showroom_bare_esp\EFI\BOOT\BOOTX64.EFI"
    if /I "%APP%"=="live" set "ARTIFACT_PATH=%BUILD_DIR%\bare\guikit_bare_live_esp\EFI\BOOT\BOOTX64.EFI"
    if /I "%APP%"=="selftest" set "ARTIFACT_PATH=%BUILD_DIR%\bare\guikit_bare_selftest_esp\EFI\BOOT\BOOTX64.EFI"
) else if /I "%ARCH%"=="loongarch64" (
    if /I "%APP%"=="showroom" set "ARTIFACT_PATH=%BUILD_DIR%\showroom\guikit_showroom_bare.elf"
    if /I "%APP%"=="live" set "ARTIFACT_PATH=%BUILD_DIR%\bare\guikit_bare_live.elf"
    if /I "%APP%"=="selftest" set "ARTIFACT_PATH=%BUILD_DIR%\bare\guikit_bare_selftest.elf"
) else (
    if /I "%APP%"=="showroom" set "ARTIFACT_PATH=%BUILD_DIR%\showroom\guikit_showroom_bare.img"
    if /I "%APP%"=="live" set "ARTIFACT_PATH=%BUILD_DIR%\bare\guikit_bare_live.img"
    if /I "%APP%"=="selftest" set "ARTIFACT_PATH=%BUILD_DIR%\bare\guikit_bare_selftest.img"
)
exit /b 0
