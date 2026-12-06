#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
REPO_ROOT="$(cd "${SCRIPT_DIR}/../.." && pwd)"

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

APK_PATH="${REPO_ROOT}/android/app/build/outputs/apk/native/${APK_SUBDIR}/${APK_NAME}"
if [[ ! -f "${APK_PATH}" ]]; then
    "${SCRIPT_DIR}/android-native-build.sh" "${CONFIG}"
fi

if ! command -v adb >/dev/null 2>&1; then
    echo "[ERROR] 'adb' (Android Platform Tools) not found in PATH." >&2
    exit 1
fi

echo "[guikit] Installing ${APK_PATH} via adb..."
adb install -r "${APK_PATH}"

echo "[guikit] Launching dev.guikit.showroom.native/dev.guikit.app.GuiKitActivity..."
adb shell am start -n "dev.guikit.showroom.native/dev.guikit.app.GuiKitActivity"
