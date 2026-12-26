#!/usr/bin/env bash
set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
ARCH="x86_64"
APP="showroom"
OUT_PATH=""
ESP_MB="64"
DATA_MB="64"
VIDEO_OPT=""
FW_DIR=""
HYBRID_FLAG=""

while [[ $# -gt 0 ]]; do
    case "$1" in
        -h|--help)
            echo "Usage: $(basename "$0") [x86_64|aarch64|riscv64|loongarch64] [showroom|live|selftest] [--out PATH] [--esp-mb N] [--data-mb N] [--video WxH@DPI] [--firmware-dir PATH] [--hybrid-mbr]"
            exit 0
            ;;
        x86_64|aarch64|riscv64|loongarch64) ARCH="$1"; shift ;;
        arm64) ARCH="aarch64"; shift ;;
        showroom|live|selftest) APP="$1"; shift ;;
        --out) OUT_PATH="$2"; shift 2 ;;
        --esp-mb) ESP_MB="$2"; shift 2 ;;
        --data-mb) DATA_MB="$2"; shift 2 ;;
        --video) VIDEO_OPT="$2"; shift 2 ;;
        --firmware-dir) FW_DIR="$2"; shift 2 ;;
        --hybrid-mbr) HYBRID_FLAG="--hybrid-mbr"; shift ;;
        *) echo "[ERROR] Unknown argument: $1" >&2; exit 1 ;;
    esac
done

if [[ -z "$OUT_PATH" ]]; then
    OUT_PATH="${ROOT_DIR}/dist/guikit_${APP}_${ARCH}_usb.img"
fi
if [[ "$ARCH" == "aarch64" ]]; then
    HYBRID_FLAG="--hybrid-mbr"
fi

BUILD_DIR="${ROOT_DIR}/build_bare_${ARCH}"
resolve_artifact() {
    case "$ARCH" in
        x86_64)
            case "$APP" in
                showroom) ARTIFACT_PATH="${BUILD_DIR}/showroom/guikit_showroom_bare_esp/EFI/BOOT/BOOTX64.EFI" ;;
                live)     ARTIFACT_PATH="${BUILD_DIR}/bare/guikit_bare_live_esp/EFI/BOOT/BOOTX64.EFI" ;;
                selftest) ARTIFACT_PATH="${BUILD_DIR}/bare/guikit_bare_selftest_esp/EFI/BOOT/BOOTX64.EFI" ;;
            esac
            ;;
        loongarch64)
            case "$APP" in
                showroom) ARTIFACT_PATH="${BUILD_DIR}/showroom/guikit_showroom_bare.elf" ;;
                live)     ARTIFACT_PATH="${BUILD_DIR}/bare/guikit_bare_live.elf" ;;
                selftest) ARTIFACT_PATH="${BUILD_DIR}/bare/guikit_bare_selftest.elf" ;;
            esac
            ;;
        *)
            case "$APP" in
                showroom) ARTIFACT_PATH="${BUILD_DIR}/showroom/guikit_showroom_bare.img" ;;
                live)     ARTIFACT_PATH="${BUILD_DIR}/bare/guikit_bare_live.img" ;;
                selftest) ARTIFACT_PATH="${BUILD_DIR}/bare/guikit_bare_selftest.img" ;;
            esac
            ;;
    esac
}

resolve_artifact
if [[ ! -f "$ARTIFACT_PATH" ]]; then
    SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
    if [[ -x "${SCRIPT_DIR}/qemu-build.sh" ]]; then
        echo "[guikit] Bare artifact not found: $ARTIFACT_PATH"
        echo "[guikit] Building $ARCH $APP Release first..."
        "${SCRIPT_DIR}/qemu-build.sh" "$ARCH" "$APP" Release
        resolve_artifact
    fi
fi

if [[ ! -f "$ARTIFACT_PATH" ]]; then
    echo "[ERROR] Bare artifact not found: $ARTIFACT_PATH" >&2
    exit 1
fi

MKUSB_BIN=""
for cand in "${ROOT_DIR}/build/guikit_mkusb" "${ROOT_DIR}/build/Release/guikit_mkusb" "${ROOT_DIR}/build/Debug/guikit_mkusb"; do
    if [[ -x "$cand" ]]; then
        MKUSB_BIN="$cand"
        break
    fi
done
if [[ -z "$MKUSB_BIN" ]]; then
    echo "[guikit] Building host guikit_mkusb tool..."
    cmake --build "${ROOT_DIR}/build" --config Release --target guikit_mkusb
    for cand in "${ROOT_DIR}/build/guikit_mkusb" "${ROOT_DIR}/build/Release/guikit_mkusb"; do
        if [[ -x "$cand" ]]; then
            MKUSB_BIN="$cand"
            break
        fi
    done
fi
if [[ -z "$MKUSB_BIN" ]]; then
    echo "[ERROR] Failed to locate built guikit_mkusb binary" >&2
    exit 1
fi

mkdir -p "$(dirname "$OUT_PATH")"
ARGS=(--arch "$ARCH" --boot "$ARTIFACT_PATH" --out "$OUT_PATH" --esp-mb "$ESP_MB" --data-mb "$DATA_MB")
if [[ -n "$VIDEO_OPT" ]]; then
    ARGS+=(--video "video=${VIDEO_OPT}")
fi
if [[ -n "$FW_DIR" ]]; then
    ARGS+=(--firmware-dir "$FW_DIR")
fi
if [[ -n "$HYBRID_FLAG" ]]; then
    ARGS+=("$HYBRID_FLAG")
fi

echo "[guikit] Creating bootable USB image: $OUT_PATH"
"$MKUSB_BIN" "${ARGS[@]}"
