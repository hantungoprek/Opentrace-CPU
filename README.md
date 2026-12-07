# Opentrace CPU v1.0.0

A standardized, offline-first, desktop-only CPU benchmark application built with C++20 and Qt 6 Widgets for macOS, Linux, and Windows.

## Purpose

CPU Benchmark measures single-core and multi-core processor performance using deterministic, in-memory synthetic compute workloads without external disk/network I/O, cloud accounts, or telemetry.

## Supported Operating Systems & Requirements

| Platform | Minimum OS | Architecture | Verification Status |
|---|---|---|---|
| **macOS** | Ventura 13.0+ | Intel `x86_64` & Apple Silicon `arm64` (Universal) | `VERIFIED` on Intel `x86_64` (`arm64` runtime `NOT TESTED`) |
| **Linux** | Ubuntu 22.04 LTS+ | `x86_64` | `NOT TESTED` (build/packaging scripts included) |
| **Windows** | Windows 10+ | `x64` | `NOT TESTED` (build/packaging scripts included) |

**Minimum Requirements:**
- 4 GB RAM recommended
- 1+ logical processor (multi-core mode recommended on 2+ logical processors)
- No root/administrator privileges required

## Algorithms & Benchmark Methodology

Three deterministic workloads are executed in sequence (Profile v1.0):

1. **Sieve of Eratosthenes** (`iterations/s`): Integer prime calculation up to `50,000,000` (validated against `3,001,134` primes). Measures integer computation, branching, and memory indexing.
2. **Matrix Multiplication (FP64)** (`GFLOPS`): `512 × 512` double-precision (`double`) matrix multiplication ($2N^3$ FLOP per iteration) with deterministic seeded inputs and checksum validation.
3. **SHA-256 Hashing** (`MB/s`): Portable NIST FIPS 180-4 SHA-256 over a deterministic `1 MiB` buffer, validated against official NIST test vectors.

### Benchmark Modes
- **Standard Benchmark (Official, ~8–9 min):** 3s warm-up (unscored) + 3 × 15s Single-Core + 10s break + 3 × 30s Multi-Core per workload, with 15s cooldowns between workloads. Official score uses the **median of 3 valid runs**.
- **Quick Test (Informational):** 2s warm-up + 1 × 10s Single-Core + 1 × 10s Multi-Core per selected workload.
- **Stress Test (Sustained, 10/20/30 min):** Multi-core sustained observation in 30s intervals (never runs indefinitely).

See [docs/BENCHMARK_METHODOLOGY.md](docs/BENCHMARK_METHODOLOGY.md) and [docs/SCORING.md](docs/SCORING.md) for full details.

## How to Run

### Desktop GUI
Launch `cpu_benchmark_gui.app` (macOS) or `cpu_benchmark_gui` (Linux/Windows):
- **Dashboard:** View CPU/OS/RAM identity and launch Standard, Quick, or Stress tests.
- **Benchmark:** Configure mode, worker count, and monitor live progress, CPU utilization, and temperature (if available).
- **Results:** Inspect Single-Core vs. Multi-Core medians, individual run consistency, and export to **JSON** or **CSV**.
- **History:** Browse, inspect, or delete local benchmark reports.
- **Settings:** Switch themes (Dark default, Light, System), default worker count, and monitoring toggles.

### Headless CLI
```bash
./cpu_benchmark_cli --info       # Display system hardware & CPU features
./cpu_benchmark_cli --quick      # Run Quick Test (~1-2 min)
./cpu_benchmark_cli --standard   # Run Official Standard Benchmark (~8-9 min)
```

## How to Interpret Results
- **Higher raw metrics** (`iterations/s`, `GFLOPS`, `MB/s`) indicate higher throughput for that specific workload.
- Compare **Single-Core** medians for per-core IPC/boost speed and **Multi-Core** medians for parallel scaling.
- Inspect **Min / Max** and individual run rows to spot thermal throttling or background interference.
- Results from Virtual Machines (`[VM]`) should not be compared directly to bare-metal hardware.

## Building & Testing

See [docs/BUILD.md](docs/BUILD.md) and [docs/TESTING.md](docs/TESTING.md) for full instructions.

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release -DENABLE_GUI=ON
cmake --build build -j
ctest --test-dir build --output-on-failure
```

## Privacy
- **100% Offline:** Zero network calls, zero telemetry, zero analytics, no accounts, no cloud services.
- **Local Data Only:** History is stored locally as JSON files and can be deleted at any time from the History view.
- **User-Initiated Export:** JSON and CSV exports only occur when explicitly triggered by the user.

## Limitations & Known Issues
- CPU temperature sensors on macOS and Windows report `Unavailable` because unprivileged public OS APIs for CPU die temperature are not available without root/kernel drivers.
- macOS `.app` release candidates are currently unsigned/unnotarized for local testing; Apple Developer signing/notarization is required for public macOS distribution.
- Linux and Windows builds have not yet been executed on native Linux/Windows hosts.

## License

Licensed under the [MIT License](LICENSE).

## Catatan Pengembangan
100 persen dibuat pakai AI, tidak 100 persen sempurna, banyak revisinya ini :D

## Disclaimer

This application measures synthetic CPU workloads. Results do not represent all real-world CPU performance and are affected by hardware, cooling, power policy, OS, compiler, background tasks, and workload implementation.
