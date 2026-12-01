# Testing & Verification Guide

## Running the Automated Test Suite (CTest)

```bash
ctest --test-dir build --output-on-failure
```

Or with a preset:

```bash
ctest --preset macos-universal-release
```

## Test Targets

1. `TestSystemInfo` (`tests/unit/test_system_info.cpp`): Verifies OS, CPU, RAM, and instruction feature detection without fabricated fields.
2. `TestBenchmarkCore` (`tests/unit/test_benchmark_core.cpp`): Verifies `BenchmarkTimer` (`steady_clock`), `CancellationToken`, median/min/max math, `WorkerManager` single/multi-thread execution, cancellation, and validation failure handling.
3. `TestSieve` (`tests/unit/test_sieve.cpp`): Verifies prime counts for limits `0, 1, 2, 10, 100, 1000, 10000, 100000` and timed single/multi-core execution.
4. `TestMatrix` (`tests/unit/test_matrix.cpp`): Verifies 2×2 analytical matrix multiplication, deterministic seeding, and FP64 GFLOPS execution.
5. `TestSHA256` (`tests/unit/test_sha256.cpp`): Verifies NIST FIPS 180-4 test vectors (empty, `"abc"`, 56-byte vector) and throughput execution.
6. `TestScheduler` (`tests/unit/test_scheduler.cpp`): Verifies `BenchmarkConfig` presets, full 3-workload pipeline execution, state transitions, and mid-run pipeline cancellation.
7. `TestMonitoringAndStorage` (`tests/unit/test_monitoring_and_storage.cpp`): Verifies `SystemMonitor` sampling, JSON/CSV serialization and file export, error handling on invalid paths, and `ResultStorage` persistence/retention/clear.
8. `TestUI` (`tests/unit/test_ui.cpp`): Runs with `QT_QPA_PLATFORM=offscreen` to verify `ThemeManager` (Dark/Light/System), `MainWindow` (min 1280×720), `ResultsWidget`, and `HistoryWidget`.

## Platform Verification Matrix

| Target | Build | Tests (8/8) | Notes |
|---|---|---|---|
| macOS 13.7.8 Intel (`x86_64`) | `VERIFIED` | `VERIFIED` | Tested directly on host (`cpu_benchmark_gui.app` + `cpu_benchmark_cli`). |
| macOS Apple Silicon (`arm64`) | `VERIFIED` (Universal slice) | `NOT TESTED` (Runtime) | Compiled & linked into Universal Binary; requires Apple Silicon hardware for runtime execution. |
| Ubuntu 22.04 LTS (`x86_64`) | `NOT TESTED` | `NOT TESTED` | Preset and packaging script provided; requires Linux host/CI. |
| Windows 10 (`x64`) | `NOT TESTED` | `NOT TESTED` | Preset and packaging script provided; requires Windows host/CI. |
