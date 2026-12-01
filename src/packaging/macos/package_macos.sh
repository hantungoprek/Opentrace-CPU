#!/usr/bin/env bash
set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/../../.." && pwd)"
BUILD_DIR="${ROOT_DIR}/build-macos-universal"
DIST_DIR="${ROOT_DIR}/dist/macos"
QT_BIN_DIR="${QT_BIN_DIR:-/Users/hantungoprek/Qt/6.5.3/macos/bin}"

echo "=== Building macOS Universal Binary (x86_64 + arm64) ==="
cmake --preset macos-universal-release -S "${ROOT_DIR}"
cmake --build --preset macos-universal-release -j"$(sysctl -n hw.ncpu)"

echo "=== Running Unit Tests ==="
ctest --preset macos-universal-release

echo "=== Deploying Qt Frameworks into .app Bundle ==="
APP_BUNDLE="${BUILD_DIR}/cpu_benchmark_gui.app"
if [ ! -d "${APP_BUNDLE}" ]; then
    echo "Error: ${APP_BUNDLE} not found."
    exit 1
fi

if [ -x "${QT_BIN_DIR}/macdeployqt" ]; then
    "${QT_BIN_DIR}/macdeployqt" "${APP_BUNDLE}" -always-overwrite
else
    echo "Warning: macdeployqt not found at ${QT_BIN_DIR}/macdeployqt"
fi

echo "=== Verifying Universal Architectures ==="
lipo -info "${APP_BUNDLE}/Contents/MacOS/cpu_benchmark_gui"
lipo -info "${BUILD_DIR}/cpu_benchmark_cli"

echo "=== Staging Release Artifacts ==="
rm -rf "${DIST_DIR}"
mkdir -p "${DIST_DIR}"
cp -R "${APP_BUNDLE}" "${DIST_DIR}/"
cp "${BUILD_DIR}/cpu_benchmark_cli" "${DIST_DIR}/"

echo "macOS release candidate staged at: ${DIST_DIR}"
