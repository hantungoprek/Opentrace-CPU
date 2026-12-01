#!/usr/bin/env bash
set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/../../.." && pwd)"
BUILD_DIR="${ROOT_DIR}/build-linux-x64"
DIST_DIR="${ROOT_DIR}/dist/linux"

echo "=== Building Linux Release (Ubuntu 22.04 LTS+) ==="
cmake --preset linux-x64-release -S "${ROOT_DIR}"
cmake --build --preset linux-x64-release -j"$(nproc)"

echo "=== Running Unit Tests ==="
ctest --preset linux-x64-release

echo "=== Generating DEB Package via CPack ==="
mkdir -p "${DIST_DIR}"
cpack --config "${BUILD_DIR}/CPackConfig.cmake" -G DEB -B "${DIST_DIR}"

echo "=== Linux Packaging Complete ==="
echo "Artifacts in: ${DIST_DIR}"
echo "Note: For AppImage, run linuxdeploy with qt plugin against ${BUILD_DIR}/cpu_benchmark_gui."
