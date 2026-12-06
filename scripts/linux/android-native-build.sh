#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
REPO_ROOT="$(cd "${SCRIPT_DIR}/../.." && pwd)"
cd "${REPO_ROOT}/android"

CONFIG="${1:-Release}"
if [[ "${CONFIG,,}" == "debug" ]]; then
    CONFIG="Debug"
    APK_SUBDIR="debug"
    APK_NAME="app-native-debug.apk"
else
    CONFIG="Release"
    APK_SUBDIR="release"
    APK_NAME="app-native-release.apk"
fi

echo "========================================================"
echo " GuiKit Android Native Build ($CONFIG) — Zero SDL3 / Zero ThorVG"
echo "========================================================"

if [[ -x "./gradlew" ]]; then
    GRADLE_CMD="./gradlew"
elif command -v gradle >/dev/null 2>&1; then
    GRADLE_CMD="gradle"
else
    echo "[ERROR] Neither ./gradlew nor system 'gradle' found in PATH." >&2
    echo "        Install Gradle or open '${REPO_ROOT}/android' in Android Studio." >&2
    exit 1
fi

"$GRADLE_CMD" "assembleNative${CONFIG}"

APK_PATH="${REPO_ROOT}/android/app/build/outputs/apk/native/${APK_SUBDIR}/${APK_NAME}"
echo ""
echo "========================================================"
echo " Android Native APK build succeeded!"
echo " APK: ${APK_PATH}"
echo "========================================================"
