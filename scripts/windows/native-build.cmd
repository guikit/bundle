@echo off
setlocal
cd /d "%~dp0..\.."

set CONFIG=Release
if /I "%~1"=="Debug" set CONFIG=Debug

set BUILD_DIR=build_native

echo ========================================================
echo  GuiKit Native Build (%CONFIG%) - Zero SDL3 / Zero ThorVG
echo ========================================================

:: Stop running guikit_showroom.exe if open so linker can overwrite it cleanly
taskkill /F /IM guikit_showroom.exe >nul 2>&1

set NEEDS_CONFIGURE=0
if not exist "%BUILD_DIR%\guikit_bundle.sln" if not exist "%BUILD_DIR%\build.ninja" if not exist "%BUILD_DIR%\Makefile" set NEEDS_CONFIGURE=1
if not exist "%BUILD_DIR%\showroom" set NEEDS_CONFIGURE=1
if exist "%BUILD_DIR%\CMakeCache.txt" (
    for /f "tokens=2 delims==" %%R in ('findstr /B /C:"CMAKE_ROOT:INTERNAL=" "%BUILD_DIR%\CMakeCache.txt" 2^>nul') do (
        if not exist "%%~R" (
            echo [INFO] Installed CMake version changed ^(stale CMAKE_ROOT: %%~R^). Resetting CMake cache...
            del /F /Q "%BUILD_DIR%\CMakeCache.txt" >nul 2>&1
            if exist "%BUILD_DIR%\CMakeFiles" rmdir /S /Q "%BUILD_DIR%\CMakeFiles"
            set NEEDS_CONFIGURE=1
        )
    )
)

if "%NEEDS_CONFIGURE%"=="1" (
    echo [INFO] Configuring CMake native-only build directory ^(%BUILD_DIR%^)...
    cmake -B "%BUILD_DIR%" -S . -UGUIKIT_BUNDLE_BUILD_DEMO -DGUIKIT_BUNDLE_BUILD_SDL=OFF -DGUIKIT_BUNDLE_BUILD_NATIVE=ON -DGUIKIT_BUNDLE_BUILD_SHOWROOM=ON -DGUIKIT_BUNDLE_BUILD_TESTS=OFF
    if errorlevel 1 (
        echo [ERROR] CMake configuration failed!
        exit /b 1
    )
)

echo [INFO] Building guikit_showroom (%CONFIG%)...
cmake --build "%BUILD_DIR%" --config %CONFIG% --target guikit_showroom --parallel
if errorlevel 1 (
    echo [ERROR] Native build failed!
    exit /b 1
)

echo.
echo ========================================================
echo  Native build succeeded ^(zero SDL3, zero ThorVG^)!
if exist "%BUILD_DIR%\%CONFIG%\guikit_showroom.exe" (
    echo  Binary: %BUILD_DIR%\%CONFIG%\guikit_showroom.exe
) else (
    echo  Binary: %BUILD_DIR%\guikit_showroom.exe
)
echo ========================================================
endlocal
