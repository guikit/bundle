@echo off
setlocal EnableDelayedExpansion
cd /d "%~dp0..\.."

set "ROOT_DIR=%CD%"
set "ARCH=x86_64"
set "APP=showroom"
set "OUT_PATH="
set "ESP_MB=64"
set "DATA_MB=64"
set "VIDEO_OPT="
set "FW_DIR="
set "HYBRID_FLAG="

:parse_args
if "%~1"=="" goto args_done
if /I "%~1"=="-h" goto show_help
if /I "%~1"=="--help" goto show_help
if /I "%~1"=="x86_64" ( set "ARCH=x86_64" & shift & goto parse_args )
if /I "%~1"=="aarch64" ( set "ARCH=aarch64" & shift & goto parse_args )
if /I "%~1"=="arm64" ( set "ARCH=aarch64" & shift & goto parse_args )
if /I "%~1"=="riscv64" ( set "ARCH=riscv64" & shift & goto parse_args )
if /I "%~1"=="loongarch64" ( set "ARCH=loongarch64" & shift & goto parse_args )
if /I "%~1"=="showroom" ( set "APP=showroom" & shift & goto parse_args )
if /I "%~1"=="live" ( set "APP=live" & shift & goto parse_args )
if /I "%~1"=="selftest" ( set "APP=selftest" & shift & goto parse_args )
if /I "%~1"=="--out" ( set "OUT_PATH=%~2" & shift & shift & goto parse_args )
if /I "%~1"=="--esp-mb" ( set "ESP_MB=%~2" & shift & shift & goto parse_args )
if /I "%~1"=="--data-mb" ( set "DATA_MB=%~2" & shift & shift & goto parse_args )
if /I "%~1"=="--video" ( set "VIDEO_OPT=%~2" & shift & shift & goto parse_args )
if /I "%~1"=="--firmware-dir" ( set "FW_DIR=%~2" & shift & shift & goto parse_args )
if /I "%~1"=="--hybrid-mbr" ( set "HYBRID_FLAG=--hybrid-mbr" & shift & goto parse_args )
echo [ERROR] Unknown argument: %~1
exit /b 1

:show_help
echo Usage: %~nx0 [x86_64^|aarch64^|riscv64^|loongarch64] [showroom^|live^|selftest] [--out PATH] [--esp-mb N] [--data-mb N] [--video WxH@DPI] [--firmware-dir PATH] [--hybrid-mbr]
exit /b 0

:args_done
if "%OUT_PATH%"=="" set "OUT_PATH=%ROOT_DIR%\dist\guikit_%APP%_%ARCH%_usb.img"
if /I "%ARCH%"=="aarch64" set "HYBRID_FLAG=--hybrid-mbr"

set "BUILD_DIR=%ROOT_DIR%\build_bare_%ARCH%"
call :resolve_artifact

if not exist "!ARTIFACT_PATH!" (
    echo [guikit] Bare artifact not found: "!ARTIFACT_PATH!"
    echo [guikit] Building %ARCH% %APP% Release first...
    call "%~dp0qemu-build.cmd" %ARCH% %APP% Release
    if errorlevel 1 exit /b 1
    call :resolve_artifact
)

if not exist "!ARTIFACT_PATH!" (
    echo [ERROR] Artifact still missing: "!ARTIFACT_PATH!"
    exit /b 1
)

set "MKUSB_EXE="
if exist "%ROOT_DIR%\build\Release\guikit_mkusb.exe" set "MKUSB_EXE=%ROOT_DIR%\build\Release\guikit_mkusb.exe"
if "!MKUSB_EXE!"=="" if exist "%ROOT_DIR%\build\Debug\guikit_mkusb.exe" set "MKUSB_EXE=%ROOT_DIR%\build\Debug\guikit_mkusb.exe"
if "!MKUSB_EXE!"=="" (
    echo [guikit] Building host guikit_mkusb tool...
    cmake --build "%ROOT_DIR%\build" --config Release --target guikit_mkusb
    if errorlevel 1 exit /b 1
    set "MKUSB_EXE=%ROOT_DIR%\build\Release\guikit_mkusb.exe"
)

for %%I in ("%OUT_PATH%") do if not exist "%%~dpI" mkdir "%%~dpI"

set "CMD_ARGS=--arch %ARCH% --boot "!ARTIFACT_PATH!" --out "%OUT_PATH%" --esp-mb %ESP_MB% --data-mb %DATA_MB%"
if not "%VIDEO_OPT%"=="" set "CMD_ARGS=!CMD_ARGS! --video video=%VIDEO_OPT%"
if not "%FW_DIR%"=="" set "CMD_ARGS=!CMD_ARGS! --firmware-dir "%FW_DIR%""
if not "%HYBRID_FLAG%"=="" set "CMD_ARGS=!CMD_ARGS! %HYBRID_FLAG%"

echo [guikit] Creating bootable USB image: "%OUT_PATH%"
"!MKUSB_EXE!" !CMD_ARGS!
exit /b %ERRORLEVEL%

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
