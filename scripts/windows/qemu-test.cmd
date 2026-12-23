@echo off
setlocal EnableDelayedExpansion
cd /d "%~dp0..\.."

set "ARCH=all"
set "CONFIG=Release"

:parse_args
if "%~1"=="" goto args_done
if /I "%~1"=="-h" goto show_help
if /I "%~1"=="--help" goto show_help
if "%~1"=="/?" goto show_help
if /I "%~1"=="all" (
    set "ARCH=all"
    shift
    goto parse_args
)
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
echo [ERROR] Unknown argument: %~1
echo Run "%~nx0 --help" for usage.
exit /b 1

:show_help
echo Usage: %~nx0 [all^|x86_64^|aarch64^|arm64^|riscv64^|rv64^|loongarch64^|la64] [Release^|Debug]
echo Defaults: all Release
exit /b 0

:args_done
if /I "%ARCH%"=="all" (
    call :test_one x86_64
    if errorlevel 1 exit /b 1
    call :test_one aarch64
    if errorlevel 1 exit /b 1
    call :test_one riscv64
    if errorlevel 1 exit /b 1
    call :test_one loongarch64
    if errorlevel 1 exit /b 1
) else (
    call :test_one %ARCH%
    if errorlevel 1 exit /b 1
)

echo.
echo [OK] All bare-metal QEMU tests passed.
endlocal & exit /b 0

:test_one
set "CUR_ARCH=%~1"
set "BUILD_DIR=build_bare_!CUR_ARCH!"
if /I "!CUR_ARCH!"=="x86_64" (
    set "ARTIFACT_PATH=!BUILD_DIR!\bare\guikit_bare_selftest_esp\EFI\BOOT\BOOTX64.EFI"
) else if /I "!CUR_ARCH!"=="loongarch64" (
    set "ARTIFACT_PATH=!BUILD_DIR!\bare\guikit_bare_selftest.elf"
) else (
    set "ARTIFACT_PATH=!BUILD_DIR!\bare\guikit_bare_selftest.img"
)

if not exist "!ARTIFACT_PATH!" (
    echo [guikit] Selftest artifact not found: "!ARTIFACT_PATH!"
    echo [guikit] Building !CUR_ARCH! selftest %CONFIG% first...
    call "%~dp0qemu-build.cmd" !CUR_ARCH! selftest %CONFIG%
    if errorlevel 1 exit /b 1
)

echo ========================================================
echo  GuiKit Bare Test (!CUR_ARCH!, %CONFIG%)
echo ========================================================
ctest --test-dir "!BUILD_DIR!" --output-on-failure
if errorlevel 1 (
    echo [ERROR] Bare test failed for !CUR_ARCH!
    exit /b 1
)
exit /b 0
