@echo off
setlocal
cd /d "%~dp0..\..\android"

set CONFIG=Release
set APK_SUBDIR=release
set APK_NAME=app-native-release.apk
if /I "%~1"=="Debug" (
    set CONFIG=Debug
    set APK_SUBDIR=debug
    set APK_NAME=app-native-debug.apk
)

echo ========================================================
echo  GuiKit Android Native Build (%CONFIG%) - Zero SDL3 / Zero ThorVG
echo ========================================================

if exist "gradlew.bat" (
    call gradlew.bat assembleNative%CONFIG%
) else (
    where gradle >nul 2>&1
    if errorlevel 1 (
        echo [ERROR] Neither gradlew.bat nor system 'gradle' found in PATH.
        echo         Install Gradle or open the 'android' directory in Android Studio.
        exit /b 1
    )
    call gradle assembleNative%CONFIG%
)
if errorlevel 1 (
    echo [ERROR] Android Native build failed!
    exit /b 1
)

echo.
echo ========================================================
echo  Android Native APK build succeeded!
echo  APK: %CD%\app\build\outputs\apk\native\%APK_SUBDIR%\%APK_NAME%
echo ========================================================
endlocal
