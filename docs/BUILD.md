# Build & Packaging Instructions

## Requirements

- **C++20 Compiler:** Apple Clang 14+, GCC 11+, or MSVC 2019+
- **CMake:** 3.20 or newer
- **Qt 6:** `Qt6Core` and `Qt6Widgets` (tested with Qt 6.5.3; optional for headless CLI/Core builds)

## Quick Build (Current Host)

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release -DENABLE_GUI=ON
cmake --build build -j
```

If Qt 6 is installed in a custom location, pass `-DCMAKE_PREFIX_PATH=/path/to/Qt/6.x.x/platform`.

## Using CMake Presets

Presets are defined in `CMakePresets.json`:

- **macOS Universal Binary (`x86_64` + `arm64`, macOS 13.0+):**
  ```bash
  cmake --preset macos-universal-release
  cmake --build --preset macos-universal-release
  ```
- **Linux (Ubuntu 22.04 LTS+):**
  ```bash
  cmake --preset linux-x64-release
  cmake --build --preset linux-x64-release
  ```
- **Windows 10+ x64:**
  ```powershell
  cmake --preset windows-x64-release
  cmake --build --preset windows-x64-release --config Release
  ```

## Packaging

- **macOS (`.app` bundle with `macdeployqt`):**
  ```bash
  ./src/packaging/macos/package_macos.sh
  ```
  Outputs staged artifacts to `dist/macos/`.
- **Linux (`.deb` via CPack):**
  ```bash
  ./src/packaging/linux/package_linux.sh
  ```
- **Windows (`.zip` + `windeployqt`):**
  ```powershell
  .\src\packaging\windows\package_windows.ps1
  ```

## Automated CI/CD (GitHub Actions)

The workflow [`.github/workflows/build-and-package.yml`](../.github/workflows/build-and-package.yml) automatically builds, runs all 8 CTest suites, and uploads executable artifacts for:
- `cpu-benchmark-macos-universal` (`.zip` containing `cpu_benchmark_gui.app` + `cpu_benchmark_cli`)
- `cpu-benchmark-linux-x64` (`.deb` package + `cpu_benchmark_gui` & `cpu_benchmark_cli` binaries)
- `cpu-benchmark-windows-x64` (`cpu_benchmark_gui.exe` + `cpu_benchmark_cli.exe` with Qt6 runtime DLLs via `windeployqt`)

Pushing a tag matching `v*` (e.g., `v1.0.0`) also publishes all packaged artifacts to GitHub Releases.
