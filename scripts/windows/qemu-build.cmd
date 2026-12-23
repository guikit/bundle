@echo off
setlocal EnableDelayedExpansion
cd /d "%~dp0..\.."

set "ARCH=x86_64"
set "ARCH_SET=0"
set "APP=all"
set "CONFIG=Release"

:parse_args
if "%~1"=="" goto args_done
if /I "%~1"=="-h" goto show_help
if /I "%~1"=="--help" goto show_help
if "%~1"=="/?" goto show_help
if /I "%~1"=="x86_64" (
    set "ARCH=x86_64"
    set "ARCH_SET=1"
    shift
    goto parse_args
)
if /I "%~1"=="aarch64" (
    set "ARCH=aarch64"
    set "ARCH_SET=1"
    shift
    goto parse_args
)
if /I "%~1"=="arm64" (
    set "ARCH=aarch64"
    set "ARCH_SET=1"
    shift
    goto parse_args
)
if /I "%~1"=="riscv64" (
    set "ARCH=riscv64"
    set "ARCH_SET=1"
    shift
    goto parse_args
)
if /I "%~1"=="rv64" (
    set "ARCH=riscv64"
    set "ARCH_SET=1"
    shift
    goto parse_args
)
if /I "%~1"=="loongarch64" (
    set "ARCH=loongarch64"
    set "ARCH_SET=1"
    shift
    goto parse_args
)
if /I "%~1"=="la64" (
    set "ARCH=loongarch64"
    set "ARCH_SET=1"
    shift
    goto parse_args
)
if /I "%~1"=="all" (
    if "!ARCH_SET!"=="0" (
        set "ARCH=all"
        set "ARCH_SET=1"
    ) else (
        set "APP=all"
    )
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
echo [ERROR] Unknown argument: %~1
echo Run "%~nx0 --help" for usage.
exit /b 1

:show_help
echo Usage: %~nx0 [x86_64^|aarch64^|arm64^|riscv64^|rv64^|loongarch64^|la64^|all] [showroom^|live^|selftest^|all] [Release^|Debug]
echo Defaults: x86_64 all Release
exit /b 0

:args_done
set "NINJA_EXE="
where ninja >nul 2>&1
if errorlevel 1 (
    call :find_vs_ninja
    if errorlevel 1 exit /b 1
)

if /I "%ARCH%"=="all" (
    call :build_one x86_64
    if errorlevel 1 exit /b 1
    call :build_one aarch64
    if errorlevel 1 exit /b 1
    call :build_one riscv64
    if errorlevel 1 exit /b 1
    call :build_one loongarch64
    if errorlevel 1 exit /b 1
) else (
    call :build_one %ARCH%
    if errorlevel 1 exit /b 1
)

endlocal & exit /b 0

:find_vs_ninja
for %%E in (Professional Community Enterprise BuildTools) do (
    if not defined NINJA_EXE (
        set "CANDIDATE=%ProgramFiles%\Microsoft Visual Studio\2022\%%E\Common7\IDE\CommonExtensions\Microsoft\CMake\Ninja\ninja.exe"
        if exist "!CANDIDATE!" set "NINJA_EXE=!CANDIDATE!"
    )
)
if not defined NINJA_EXE (
    echo [ERROR] Ninja not found in PATH or Visual Studio 2022 directories.
    exit /b 1
)
exit /b 0

:build_one
set "CUR_ARCH=%~1"
set "BUILD_DIR=build_bare_!CUR_ARCH!"
if /I "!CUR_ARCH!"=="x86_64" (
    set "TOOLCHAIN=bare/third_party/bare/cmake/toolchains/x86_64-uefi.cmake"
    set "SUFFIX=esp"
) else if /I "!CUR_ARCH!"=="aarch64" (
    set "TOOLCHAIN=bare/third_party/bare/cmake/toolchains/aarch64-bare.cmake"
    set "SUFFIX=image"
) else if /I "!CUR_ARCH!"=="riscv64" (
    set "TOOLCHAIN=bare/third_party/bare/cmake/toolchains/riscv64-bare.cmake"
    set "SUFFIX=image"
) else (
    set "TOOLCHAIN=bare/third_party/bare/cmake/toolchains/loongarch64-bare.cmake"
    set "SUFFIX=image"
)

if /I "%APP%"=="showroom" set "TARGETS=guikit_showroom_bare_!SUFFIX!"
if /I "%APP%"=="live" set "TARGETS=guikit_bare_live_!SUFFIX!"
if /I "%APP%"=="selftest" set "TARGETS=guikit_bare_selftest_!SUFFIX!"
if /I "%APP%"=="all" set "TARGETS=guikit_showroom_bare_!SUFFIX! guikit_bare_live_!SUFFIX! guikit_bare_selftest_!SUFFIX!"

echo ========================================================
echo  GuiKit Bare Build (!CUR_ARCH!, %APP%, %CONFIG%)
echo ========================================================

set "NEEDS_CONFIGURE=0"
if not exist "!BUILD_DIR!\build.ninja" set "NEEDS_CONFIGURE=1"
if "!NEEDS_CONFIGURE!"=="0" (
    findstr /B /C:"CMAKE_BUILD_TYPE:STRING=%CONFIG%" "!BUILD_DIR!\CMakeCache.txt" >nul 2>&1
    if errorlevel 1 set "NEEDS_CONFIGURE=1"
)
if "!NEEDS_CONFIGURE!"=="0" if /I "%CONFIG%"=="Release" (
    findstr /B /C:"CMAKE_CXX_FLAGS_RELEASE:STRING=-O" "!BUILD_DIR!\CMakeCache.txt" >nul 2>&1
    if errorlevel 1 set "NEEDS_CONFIGURE=1"
)

if "!NEEDS_CONFIGURE!"=="1" (
    echo [INFO] Configuring CMake bare build directory ^(!BUILD_DIR!, %CONFIG%^)...
    if defined NINJA_EXE (
        cmake -B "!BUILD_DIR!" -S . -G Ninja "-DCMAKE_MAKE_PROGRAM=!NINJA_EXE!" -DCMAKE_BUILD_TYPE=%CONFIG% -DCMAKE_TOOLCHAIN_FILE=!TOOLCHAIN!
    ) else (
        cmake -B "!BUILD_DIR!" -S . -G Ninja -DCMAKE_BUILD_TYPE=%CONFIG% -DCMAKE_TOOLCHAIN_FILE=!TOOLCHAIN!
    )
    if errorlevel 1 (
        echo [ERROR] CMake configuration failed for !CUR_ARCH!
        exit /b 1
    )
)

echo [INFO] Building !TARGETS! ...
cmake --build "!BUILD_DIR!" --target !TARGETS! --parallel
if errorlevel 1 (
    echo [ERROR] Bare build failed for !CUR_ARCH!
    exit /b 1
)

echo.
echo [OK] Bare build succeeded ^(!CUR_ARCH!, %CONFIG%^):
call :print_outputs "!CUR_ARCH!" "!BUILD_DIR!"
echo.
exit /b 0

:print_outputs
set "OUT_ARCH=%~1"
set "OUT_DIR=%~2"
if /I "!OUT_ARCH!"=="x86_64" (
    if /I "%APP%"=="showroom" echo   !OUT_DIR!\showroom\guikit_showroom_bare_esp\EFI\BOOT\BOOTX64.EFI
    if /I "%APP%"=="live" echo   !OUT_DIR!\bare\guikit_bare_live_esp\EFI\BOOT\BOOTX64.EFI
    if /I "%APP%"=="selftest" echo   !OUT_DIR!\bare\guikit_bare_selftest_esp\EFI\BOOT\BOOTX64.EFI
    if /I "%APP%"=="all" (
        echo   !OUT_DIR!\showroom\guikit_showroom_bare_esp\EFI\BOOT\BOOTX64.EFI
        echo   !OUT_DIR!\bare\guikit_bare_live_esp\EFI\BOOT\BOOTX64.EFI
        echo   !OUT_DIR!\bare\guikit_bare_selftest_esp\EFI\BOOT\BOOTX64.EFI
    )
) else if /I "!OUT_ARCH!"=="loongarch64" (
    if /I "%APP%"=="showroom" echo   !OUT_DIR!\showroom\guikit_showroom_bare.elf
    if /I "%APP%"=="live" echo   !OUT_DIR!\bare\guikit_bare_live.elf
    if /I "%APP%"=="selftest" echo   !OUT_DIR!\bare\guikit_bare_selftest.elf
    if /I "%APP%"=="all" (
        echo   !OUT_DIR!\showroom\guikit_showroom_bare.elf
        echo   !OUT_DIR!\bare\guikit_bare_live.elf
        echo   !OUT_DIR!\bare\guikit_bare_selftest.elf
    )
) else (
    if /I "%APP%"=="showroom" echo   !OUT_DIR!\showroom\guikit_showroom_bare.img
    if /I "%APP%"=="live" echo   !OUT_DIR!\bare\guikit_bare_live.img
    if /I "%APP%"=="selftest" echo   !OUT_DIR!\bare\guikit_bare_selftest.img
    if /I "%APP%"=="all" (
        echo   !OUT_DIR!\showroom\guikit_showroom_bare.img
        echo   !OUT_DIR!\bare\guikit_bare_live.img
        echo   !OUT_DIR!\bare\guikit_bare_selftest.img
    )
)
exit /b 0
