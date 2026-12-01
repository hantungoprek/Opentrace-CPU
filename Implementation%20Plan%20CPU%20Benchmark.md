# CPU Benchmark — Implementation Plan v1.0

**Status:** Pre-coding baseline / implementation boundary  
**Target:** Desktop-only CPU benchmark for macOS, Linux, and Windows  
**Rule:** Do not begin implementation until this plan is reviewed and approved.

---

## 0. AI Coding Boundary

Implement only features, algorithms, platforms, and methods specified here. If a requirement is technically infeasible, explain the issue, impact, and proposed alternative; do not silently change the specification.

- Do not start coding before the plan is approved.
- Work one milestone at a time.
- Do not alter workload algorithms, input sizes, precision, durations, repeat count, scoring, or worker policy without approval.
- Never claim a build, test, compatibility check, or benchmark succeeded unless it was actually executed.
- Report each verification as `VERIFIED`, `NOT TESTED`, `BLOCKED`, or `FAILED`.
- Report files created/changed, dependencies, decisions, test results, known issues, and next milestone.
- Do not hide errors, disable tests to make a build pass, replace failed workloads with dummy workloads, or invent scores.
- No scope creep: no leaderboard, cloud, login, telemetry, GPU, disk, network, overclocking, fan control, or database benchmarking without approval.

## 1. Objective and Scope

### 1.1 Objective

Measure CPU performance using standardized, controlled, synthetic compute workloads. The application must support:

- Single-thread performance.
- Multi-thread throughput.
- Integer-oriented computation.
- Floating-point computation.
- Cryptographic hashing throughput.
- Repeatable results and validation.
- CPU/system information.
- Local benchmark history and export.
- Sustained performance observations, where available.

### 1.2 Non-goals for v1.0

Explicitly excluded:

- GPU, gaming, 3D rendering, AI/ML benchmarks.
- Separate RAM-bandwidth, storage, SSD/HDD, database, network, or browser tests.
- Battery-life testing.
- Online leaderboard, accounts, cloud service, telemetry, or remote workload downloads.
- Overclocking, voltage changes, fan controls.
- Unlimited burn-in/stress testing.
- Automated cloud benchmarking.

## 2. Supported Platforms and Compatibility

| Platform | Minimum OS | Architectures / Notes |
|---|---|---|
| macOS | Ventura 13.0 | Intel x86-64 and Apple Silicon ARM64; Universal Binary desired |
| Linux | Ubuntu 22.04 LTS | x86-64 baseline; native Linux execution |
| Windows | Windows 10 | x86-64 |

### Compatibility rules

- Do not use APIs unavailable on minimum OS versions without a fallback.
- Do not assume AVX2, AVX-512, NEON, AES-NI, or other CPU instruction support.
- Detect CPU features before using specialized code.
- Keep a portable baseline implementation.
- Sensor/system-information failure must not prevent benchmarking.
- Never fabricate unavailable CPU, frequency, core, RAM, or sensor data; display `Unavailable`.
- Minimum operational recommendation: 4 GB RAM. Multi-core mode recommended on systems with at least two logical processors. Single-core should still work on a one-logical-processor system.

## 3. Technology Stack

| Component | Technology |
|---|---|
| Core language | C++20 |
| UI | Qt 6 Widgets |
| Build system | CMake |
| Threading | Standard C++ threading (`std::thread` or equivalent standard primitives) |
| Timing | `std::chrono::steady_clock` |
| Serialization | JSON library, version pinned |
| Tests | CTest |
| Toolchains | Clang, GCC, MSVC as appropriate |

### Stack rules

- Benchmark core must not depend on the UI.
- UI must not run heavy computation on the main thread.
- Core must be testable without the GUI through a test/CLI harness.
- Keep dependencies minimal, pinned, and documented.
- No database engine or external service.
- Document build toolchain and compiler flags.

## 4. Architecture and Module Boundaries

### 4.1 Layers

1. **Presentation/UI:** Dashboard, benchmark selection, progress, results, history, settings.
2. **Application controller:** State machine, scheduling, cancellation, orchestration.
3. **Benchmark engine:** Workloads, timing, repeat runs, validation, metrics.
4. **Worker management:** Thread lifecycle, synchronization, partitioning, exceptions.
5. **System information:** CPU, OS, architecture, logical/physical core information, RAM, features.
6. **Monitoring:** Optional CPU utilization and thermal sensors.
7. **Storage/export:** Local history, JSON report, CSV export.

### 4.2 Boundaries

- UI does not calculate benchmark scores.
- Workload implementations are isolated modules.
- Timer and result model are core modules.
- Platform-specific system/sensor code lives behind interfaces.
- Storage is only for settings and benchmark reports; it is not part of workload input or timing.
- Benchmark engine must not perform network or file I/O during timed workload.

## 5. Benchmark Workloads

Three primary workloads are required. All use deterministic synthetic inputs, in-memory computation, validation, and no external I/O.

### 5.1 A — Sieve of Eratosthenes

**Purpose:** Integer-oriented calculation, indexing, branch behavior, and memory access.

**Algorithm:** Standard Sieve of Eratosthenes.

Pseudocode:

```text
function sieve(limit):
    create flags[0..limit]
    initialize all values as prime candidates
    flags[0] = false
    flags[1] = false

    for p from 2 while p*p <= limit:
        if flags[p]:
            for multiple from p*p to limit step p:
                flags[multiple] = false

    return count of remaining primes
```

**Standard workload profile**

| Parameter | Value |
|---|---|
| Limit | 50,000,000 |
| Data | In-memory bitmap/boolean representation (implementation chosen and documented) |
| Allocation | Outside timed section |
| Input | Fixed profile |
| Warm-up | 3 seconds |
| Single-core | 15 seconds × 3 measured runs |
| Multi-core | 30 seconds × 3 measured runs |
| Validation | Prime count against known reference |
| Metric | Completed iterations per second |

**Correctness requirements**

- Validate prime counts using known reference values.
- Do not issue a valid score if correctness fails.
- Ensure compiler cannot eliminate the computation.
- Input/workload profile must remain equivalent across platforms.

**Multi-core**

Use valid partitioning (e.g., segmented sieve or independent validated partitions). Each worker owns a defined range/segment; avoid data races. All worker outputs must be validated. Document memory footprint and partition method. Do not simply run competing copies over shared data without a defined methodology.

### 5.2 B — Matrix Multiplication

**Purpose:** Floating-point throughput, cache/data locality, and compiler vectorization behavior.

Operation:

`C = A × B`

`C[i,j] = sum over k of A[i,k] × B[k,j]`

**Standard workload profile**

| Parameter | Value |
|---|---|
| Precision | FP64 / `double` |
| Matrix dimensions | 512 × 512 |
| A and B | Deterministically seeded input |
| C | Output |
| Warm-up | 3 seconds |
| Single-core | 15 seconds × 3 |
| Multi-core | 30 seconds × 3 |
| Allocation | Outside main timed section |
| Validation | Numerical tolerance + checksum |
| Metric | GFLOPS |

**Operation count convention:** One multiply plus one add = 2 FLOP. For one full multiplication of N×N matrices, nominal operation count is `2N³`. GFLOPS = operation count / elapsed seconds / 1e9.

**Implementation requirements**

- Matrix storage/layout is consistent and documented.
- Deterministic seed/input.
- Numerical validation with appropriate floating-point tolerance.
- Compiler and optimization flags recorded.
- CPU-only; no GPU.
- No external BLAS in baseline unless separately approved.
- Allocation excluded from timed compute section.
- Output must be consumed so compiler cannot remove computation.
- Multi-core workers partition rows/blocks; no overlapping output writes.
- Avoid false sharing where practical.
- Record worker count and optional scaling metrics, but scaling efficiency is not the primary score.

### 5.3 C — SHA-256

**Purpose:** Integer/bitwise throughput: XOR, shifts, rotations, additions, message schedule, and compression rounds.

**Standard workload profile**

| Parameter | Value |
|---|---|
| Algorithm | SHA-256 |
| Input | Deterministic synthetic buffer |
| Buffer size | 1 MiB per stream |
| Warm-up | 3 seconds |
| Single-core | 15 seconds × 3 |
| Multi-core | 30 seconds × 3 |
| Input preparation | Outside timed section |
| Validation | Standard known vectors + digest validation |
| Metrics | MB/s and hashes/s |

**Implementation requirements**

- Conform to SHA-256 standard.
- Pass standard test vectors including empty input, `abc`, and longer known vectors.
- Input buffer is prepared before timing.
- Workers use independent buffers or safe partitioning.
- No disk I/O.
- Digest is consumed and validated.
- No hash chaining unless specifically defined and approved.

**Acceleration policy**

- Implementation path must be explicit and detectable.
- No silent differences between OS builds.
- Specialized acceleration may exist only if reported and validated.
- Portable baseline must remain available.
- Report implementation path and relevant CPU feature use.
- v1.0 score policy must decide whether official score uses portable-only code or separate portable/accelerated scores; this must be technically validated and approved before implementation of final SHA scoring.

## 6. Benchmark Modes and Schedule

### 6.1 Quick Test (informational)

- Warm-up: 2 seconds per workload/mode.
- One measured run per workload/mode.
- 10 seconds single-core.
- 10 seconds multi-core.
- No median-of-three.
- Clearly labeled `Quick / Informational`; not an official score.

### 6.2 Standard Benchmark (official scoring mode)

| Parameter | Value |
|---|---|
| Warm-up | 3 seconds per workload/mode |
| Single-core | 15 seconds × 3 runs per workload |
| Multi-core | 30 seconds × 3 runs per workload |
| Break between phases | 10 seconds |
| Cooldown between workloads | 15 seconds |
| Scoring | Median of 3 valid runs |

**Order**

1. Collect system information.
2. Check system state and warn about high background activity.
3. Sieve warm-up.
4. Sieve single-core × 3.
5. 10-second break.
6. Sieve multi-core × 3.
7. 15-second cooldown.
8. Matrix warm-up.
9. Matrix single-core × 3.
10. 10-second break.
11. Matrix multi-core × 3.
12. 15-second cooldown.
13. SHA-256 warm-up.
14. SHA-256 single-core × 3.
15. 10-second break.
16. SHA-256 multi-core × 3.
17. Validate all outputs.
18. Calculate raw metrics and scores.
19. Save report.
20. Display results.

**Target total:** approximately 8–9 minutes based on locked timed sections, breaks, and cooldowns, plus setup/finalization overhead. Show estimated duration before start and actual elapsed time after completion. Do not promise an exact wall-clock duration.

### 6.3 Stress Test (informational, not score ranking)

- User-selectable 10, 20, or 30 minutes.
- Default workload: Matrix Multiplication.
- Workload selection allowed.
- Never runs automatically.
- Never runs indefinitely.
- Cancel must be available.
- Show throughput by interval and performance change from initial baseline.
- Temperature monitoring optional.
- No sensor is required for the test to run.
- Not a burn-in certification or guarantee of hardware stability.

## 7. Timing and Measurement Integrity

- Use `std::chrono::steady_clock`.
- No wall-clock time for performance measurement.
- Exclude warm-up from scores.
- Exclude input initialization and main allocation from timed section.
- Prepare workers before timed sections when practical.
- Do not update UI every iteration.
- Limit UI update rate.
- Do not log every iteration.
- Validation normally occurs after measurement.
- Cancellation overhead is not scored.
- Each run records actual elapsed time.
- Use consistent workload definitions across platforms.

### Repeat policy

Standard uses 3 runs per test.

Record run 1, run 2, run 3, median, minimum, maximum, and optional variance/coefficient of variation. Failed runs are not silently replaced with zero. If fewer than 3 valid runs exist, the standard result is incomplete and no official median score is issued. Explain failure.

## 8. Threading and Core Scaling

### Single-core

- Exactly one compute worker.
- UI thread does not compute.
- Worker remains dedicated to the run.
- Do not require thread pinning; affinity is not mandatory in v1.0.

### Multi-core

- Default worker count: available logical processors.
- Display worker count before start and record it.
- Do not oversubscribe by default.
- One-logical-processor systems may run with one worker and must not crash.
- No CPU affinity requirement in v1.0.
- Record worker count and any detected limitation.

### System information

Report where available:

- CPU vendor and model.
- Architecture.
- Logical processors.
- Physical cores (only if reliably detected).
- Base/runtime frequency (only if reliably available).
- OS name/version.
- Total RAM.
- Compiler and version.
- Build type and relevant compiler flags.
- CPU instruction feature set.
- Benchmark app version and benchmark profile version.

Unavailable values must be explicitly labeled `Unavailable`; never guessed.

## 9. Scoring

### 9.1 Raw metrics (primary)

| Workload | Raw metric | Unit |
|---|---|---|
| Sieve | Completed iterations | iterations/s |
| Matrix | Floating-point throughput | GFLOPS |
| SHA-256 | Data throughput | MB/s |
| SHA-256 | Digest throughput | hashes/s |

Always prioritize raw metrics. Do not force all workloads into one opaque score.

### 9.2 Single/multi-core results

For each workload show:

- Single-core median.
- Multi-core median.
- Individual run values.
- Min/max.
- Consistency/variance if available.
- Actual elapsed time.
- Worker count.

### 9.3 Aggregate score

- Optional; not the default primary display.
- Requires normalized scores and a clearly defined reference baseline.
- Geometric mean is preferred for aggregating relative performance if a valid reference methodology is adopted.
- Formula and reference data must be transparent.
- Do not invent arbitrary scores (e.g., 0–1000) without a defensible basis.
- Aggregate score policy is a pre-coding technical decision requiring approval.

## 10. UI/UX

### Design direction

- Desktop-first.
- Clean, minimal, dark mode default; light and system themes supported.
- Avoid excessive animation and decorative gauges.
- UI remains responsive during load.
- Target minimum design resolution 1280×720.
- Support high-DPI/display scaling.
- Basic keyboard accessibility.

### Navigation

1. Dashboard
2. Benchmark
3. Results
4. History
5. Settings
6. About

### Dashboard

Show CPU name, architecture, logical/physical cores when available, OS, RAM, app/profile version, last benchmark, and entry points to Quick, Standard, and Stress tests.

### Benchmark screen

Show workload selection, mode, duration, worker count, estimate, high background load warning if detectable, Start and Cancel controls.

### During test

Show current workload/mode, run index and count, elapsed time, remaining-time estimate, worker count, progress, optional CPU utilization and temperature. Cancel available. UI updates must not materially affect workload.

### Result screen

Show completion/validity status, system identity, test conditions, Sieve/Matrix/SHA raw results, single/multi-core results, repeat consistency, elapsed duration, warnings, and export options. Do not rely only on a total score.

### History

Local list of previous reports: date, CPU, OS, mode, scores, duration, status. Provide detail view and configurable/reasonable retention limit.

## 11. Monitoring

Monitoring is informational and optional.

### CPU utilization

- Optional.
- Sampling interval: 1–2 seconds.
- Low-overhead.
- OS sampling methods may differ; document limitations.
- Utilization is not a score.

### Temperature

| Platform | Possible source | Optional |
|---|---|---|
| macOS | Compatible sensor/API provider | Yes |
| Linux | hwmon/sysfs | Yes |
| Windows | Compatible API/provider | Yes |

- Missing sensors never block benchmark.
- No root/admin requirement for normal benchmark.
- Do not mislabel motherboard or other sensors as CPU temperature.
- No estimates presented as actual sensor readings.
- Thermal warnings only when readings are reliable.
- Sustained performance drop may be reported without diagnosing hardware failure.

## 12. Storage, Report Schema, and Privacy

### Storage

No database engine for workload. Local files only for settings/history/report.

Formats:

- JSON for complete benchmark reports.
- CSV for spreadsheet-friendly exports.
- JSON for configuration where appropriate.

### Report data

- Schema version.
- Report ID.
- Timestamp.
- App version and build.
- Benchmark profile version.
- OS/version.
- CPU/model/vendor.
- Architecture.
- Physical/logical core counts.
- Total RAM.
- Compiler and flags.
- Workload parameters.
- Warm-up/run durations.
- Individual raw run scores.
- Median/min/max/optional variability.
- Worker count.
- Validation status.
- CPU features/implementation path.
- Optional sensor/monitor data.
- Warnings/errors.

### Example JSON schema shape

```json
{
  "schema_version": 1,
  "app_version": "1.0.0",
  "benchmark_mode": "standard",
  "system": {
    "cpu_name": "Detected CPU",
    "architecture": "x86_64",
    "logical_processors": 8,
    "physical_cores": null,
    "os_name": "Linux",
    "os_version": "22.04"
  },
  "test_configuration": {
    "warmup_seconds": 3,
    "single_core_seconds": 15,
    "multi_core_seconds": 30,
    "repeat_count": 3
  },
  "results": {
    "sieve": {
      "single_core": {
        "runs": [],
        "median": null,
        "unit": "iterations_per_second",
        "validation": "passed"
      },
      "multi_core": {
        "runs": [],
        "median": null,
        "unit": "iterations_per_second",
        "validation": "passed"
      }
    },
    "matrix": {},
    "sha256": {}
  }
}
```

This is schema illustration only; no fabricated results.

### Privacy

- Offline-first.
- No network calls.
- No telemetry/analytics.
- No accounts/login.
- No cloud.
- No automatic crash uploads.
- History is local.
- User can delete history.
- Export is user-initiated.

## 13. Error Handling, States, and Cancellation

### State machine

```mermaid
stateDiagram-v2
    Idle --> Preparing
    Preparing --> Warmup
    Warmup --> Running
    Running --> Validating
    Validating --> Completed
    Running --> CancelRequested
    Warmup --> CancelRequested
    Preparing --> Failed
    Running --> Failed
    Validating --> Failed
    CancelRequested --> Cancelled
    Completed --> Idle
    Failed --> Idle
    Cancelled --> Idle
```

### States

Idle, Preparing, Warm-up, Running, Validating, Completed, Cancel Requested, Cancelled, Failed.

### Cancellation

- Cooperative cancellation token/request.
- Signal all workers.
- Workers stop at safe checkpoints.
- No forced thread termination.
- Join/cleanup safely.
- Avoid deadlock.
- Mark report cancelled/incomplete if appropriate.
- Never score a cancelled standard run as valid.

### Errors to handle

Worker creation, allocation failure, unsupported CPU feature, sensor failure, serialization/write failure, invalid configuration, workload validation failure, synchronization errors, unexpected exceptions.

## 14. Performance Integrity / Anti-cheating

- Use appropriate Release compiler optimization.
- Prevent dead-code elimination by consuming and validating output.
- Record compiler version/flags.
- No unsafe semantic-changing optimization without documented approval.
- SIMD is allowed only when detected, reported, and validated; portable baseline remains.
- No random/precomputed/fabricated scores.
- No score multipliers based on CPU model/vendor.
- No skipped workload without explicit status.
- Incorrect checksum, digest, prime count, matrix result, or incomplete run invalidates that workload score.

## 15. Fairness and Reproducibility

### Fixed across platforms

- Algorithm.
- Input seed.
- Matrix dimensions.
- Precision.
- Sieve limit.
- SHA input size.
- Warm-up.
- Run duration.
- Repeat count.
- Worker policy.
- Scoring formula.

### Record, do not lock

- CPU model/microarchitecture.
- Core/thread count.
- RAM.
- OS.
- Compiler/toolchain.
- Optimization flags.
- SIMD/acceleration path.
- Thermal/power condition when detectable.
- Background load.
- Virtualization when detectable.

VMs may run the benchmark. Detect/report virtualization where possible. Do not automatically compare VM scores as equivalent to bare metal.

## 16. Settings

- Dark, light, system theme.
- Default benchmark mode.
- Worker count setting (default auto).
- Standard profile read-only in v1.0.
- Stress duration.
- History retention.
- Export directory.
- CPU utilization monitoring toggle.
- Temperature monitoring toggle.
- Stress-test confirmation.
- About/version.

Settings must not silently alter the fixed Standard profile. Future methodology changes require profile versioning.

## 17. Export

### CSV fields

CPU, OS, timestamp, workload, mode, run index, duration, score, unit, worker count, validation, compiler/build, sensor data if available.

### JSON

Full structured report, system metadata, config, raw runs, validation, and warnings.

### Integrity

- UTF-8.
- Handle invalid path/permissions.
- Avoid silent overwrite.
- Timestamp-based default filenames.
- Export must not alter stored results.

## 18. Testing

### Unit tests

**Sieve:** limits 0, 1, 2, 10, 100, larger limits, known prime counts.

**Matrix:** 1×1, 2×2, deterministic small matrices, known result, tolerance, checksum, threaded partition.

**SHA-256:** empty input, `abc`, known longer vectors, deterministic buffers, multithreaded validation.

### Thread tests

1 worker, 2 workers, all logical processors, worker exception, cancellation, repeated start/stop, race/data-race tests.

### UI tests

Start, cancel, completed, failed, progress, responsiveness, results, export, history, settings, theme.

### Platform test matrix

- macOS Ventura minimum (Intel).
- macOS Apple Silicon.
- Ubuntu 22.04 LTS.
- Windows 10 x64.

Never claim all targets verified from a single platform build.

## 19. Build, Packaging, and Release

### macOS

- Ventura 13+.
- Intel x86-64 and ARM64.
- Universal Binary target.
- `.app` package.
- Signing/notarization evaluated for public distribution.
- No Homebrew runtime dependency required.

### Linux

- Ubuntu 22.04 LTS validation.
- DEB and AppImage target.
- Dependencies documented/bundled as appropriate.
- No root needed for normal benchmark.
- No kernel modification.

### Windows

- Windows 10 x64 validation.
- Installer and uninstaller.
- Runtime dependency packaging.
- No admin privileges for normal benchmark where possible.
- No unnecessary registry changes.
- No background service.

### Versioning

Semantic versioning: MAJOR.MINOR.PATCH. Benchmark profile version is separate from app version. Methodology changes must increment profile version and be documented.

## 20. Repository Structure (Target)

```text
cpu-benchmark/
├── CMakeLists.txt
├── CMakePresets.json
├── README.md
├── LICENSE
├── docs/
│   ├── IMPLEMENTATION_PLAN.md
│   ├── BENCHMARK_METHODOLOGY.md
│   ├── SCORING.md
│   ├── BUILD.md
│   └── TESTING.md
├── src/
│   ├── app/
│   │   ├── main.cpp
│   │   └── application.cpp
│   ├── ui/
│   │   ├── dashboard/
│   │   ├── benchmark/
│   │   ├── results/
│   │   ├── history/
│   │   ├── settings/
│   │   └── common/
│   ├── core/
│   │   ├── benchmark/
│   │   │   ├── benchmark_controller.cpp
│   │   │   ├── benchmark_runner.cpp
│   │   │   ├── benchmark_config.cpp
│   │   │   ├── benchmark_result.cpp
│   │   │   ├── benchmark_timer.cpp
│   │   │   └── score_calculator.cpp
│   │   ├── workloads/
│   │   │   ├── sieve/
│   │   │   ├── matrix/
│   │   │   └── sha256/
│   │   ├── threading/
│   │   │   ├── worker_manager.cpp
│   │   │   └── cancellation_token.cpp
│   │   ├── system/
│   │   │   ├── cpu_info.cpp
│   │   │   ├── os_info.cpp
│   │   │   ├── memory_info.cpp
│   │   │   └── cpu_features.cpp
│   │   ├── monitoring/
│   │   │   ├── cpu_usage/
│   │   │   └── temperature/
│   │   ├── storage/
│   │   │   ├── result_storage.cpp
│   │   │   ├── json_export.cpp
│   │   │   └── csv_export.cpp
│   │   └── platform/
│   │       ├── macos/
│   │       ├── linux/
│   │       └── windows/
│   ├── tests/
│   │   ├── unit/
│   │   ├── integration/
│   │   ├── threading/
│   │   └── platform/
│   ├── resources/
│   │   ├── icons/
│   │   └── themes/
│   └── packaging/
│       ├── macos/
│       ├── linux/
│       └── windows/
```

This is the intended structure, not a mandate to create empty folders/files all at once. Add files as each module is implemented.

## 21. Implementation Milestones

### Phase 0 — Foundation

- Repository setup.
- CMake configuration.
- C++20.
- Qt integration.
- OS detection.
- CPU/system info.
- Basic app shell.
- Unit test infrastructure.

**Deliverable:** Empty app builds on the developer's available platform.

### Phase 1 — Benchmark Core

- Engine independent of UI.
- Timer.
- Workload interface.
- Worker management.
- Cancellation.
- Result model.
- Validation interface.

**Deliverable:** Core can run via CLI/test harness.

### Phase 2 — Workloads

- Sieve.
- Matrix multiplication.
- SHA-256.
- Correctness tests.
- Deterministic inputs.
- Checksum/digest validation.

**Deliverable:** All three algorithms pass unit tests.

### Phase 3 — Scheduler

- Quick.
- Standard.
- Single-core.
- Multi-core.
- Warm-up.
- Repeated runs.
- Median.
- Cancellation.
- Error states.

**Deliverable:** Measurable benchmark without UI.

### Phase 4 — Desktop UI

- Dashboard.
- Benchmark screen.
- Live state/progress.
- Result screen.
- Settings.
- History.

**Deliverable:** End-to-end desktop app.

### Phase 5 — Monitoring and Export

- CPU utilization.
- Optional temperature.
- JSON.
- CSV.
- Local history.
- Privacy review.

**Deliverable:** Reports saved/read correctly.

### Phase 6 — Cross-platform

- macOS Intel.
- macOS ARM64.
- Ubuntu 22.04.
- Windows 10.
- Packaging.
- Compatibility verification.

**Deliverable:** Release candidate for each target.

### Phase 7 — Release v1.0

- Final test pass.
- Bug fixes.
- README and documentation.
- License.
- Build instructions.
- Methodology docs.
- Release artifacts.

**Deliverable:** CPU Benchmark v1.0.

## 22. Acceptance Criteria

### Core

- [ ] C++20 builds.
- [ ] Core/UI separated.
- [ ] Benchmark runnable without GUI.
- [ ] Monotonic timer.
- [ ] Correct worker lifecycle.
- [ ] Cancellation works.
- [ ] No data races found in tests.
- [ ] No workload silently skipped.

### Algorithms

- [ ] Sieve known prime-count validation passes.
- [ ] Matrix numerical validation passes.
- [ ] SHA-256 standard vectors pass.
- [ ] Inputs deterministic.
- [ ] Outputs consumed.
- [ ] Workloads not trivially optimized away.
- [ ] Unit tests exist for all workloads.

### Benchmark

- [ ] Warm-up excluded.
- [ ] Single-core works.
- [ ] Multi-core works.
- [ ] Worker count recorded.
- [ ] Three Standard repeats completed.
- [ ] Median correct.
- [ ] Invalid run does not receive official score.
- [ ] Estimated duration shown.
- [ ] Actual duration recorded.
- [ ] Background-load warning implemented.

### UI

- [ ] UI remains responsive.
- [ ] Start/cancel work.
- [ ] Progress accurate.
- [ ] Completed/failed states correct.
- [ ] Results screen works.
- [ ] History works.
- [ ] Export works.

### System information

- [ ] CPU identity detected or marked unavailable.
- [ ] Logical processor count correct.
- [ ] OS and architecture detected.
- [ ] RAM shown if available.
- [ ] No fabricated information.

### Platform

- [ ] macOS Ventura minimum tested.
- [ ] Intel Mac tested.
- [ ] Apple Silicon tested.
- [ ] Ubuntu 22.04 tested.
- [ ] Windows 10 tested.
- [ ] Packages launch with dependencies resolved.
- [ ] Normal benchmark does not require admin/root.

### Privacy

- [ ] No telemetry.
- [ ] No network calls.
- [ ] No account.
- [ ] No cloud.
- [ ] History local.
- [ ] Export user initiated.

## 23. README and Documentation

README must include:

- Project name and purpose.
- Screenshots.
- Supported OS.
- Minimum requirements.
- Benchmark methodology.
- Algorithms.
- Raw score interpretation.
- How to run.
- How to interpret results.
- Build instructions.
- Limitations.
- Privacy.
- License.
- Known issues.

**Disclaimer:** This application measures synthetic CPU workloads. Results do not represent all real-world CPU performance and are affected by hardware, cooling, power policy, OS, compiler, background tasks, and workload implementation.

## 24. Decisions Locked vs. Technical Validation Required

### Locked — AI must not change

- Desktop-only.
- macOS Ventura 13+.
- Ubuntu 22.04 LTS+.
- Windows 10+.
- C++20 core.
- Qt 6 UI.
- CMake.
- CPU-only.
- Offline.
- No database.
- No network.
- Three workloads.
- Quick / Standard / Stress modes.
- Single-core and multi-core.
- Three Standard repetitions.
- Median score.
- Local JSON and CSV export.
- Privacy by default.

### Requires technical validation before final workload coding

- Exact compiler flags per platform.
- SHA-256 implementation and acceleration policy.
- Matrix kernel optimization policy.
- Sieve multi-core segmentation.
- Exact Standard runtime overhead.
- Correctness reference values.
- Cross-platform sensor APIs.
- Packaging and signing.
- Optional aggregate score formula.

Unresolved technical decisions do not authorize AI to decide silently. AI must provide proposal, rationale, and impact, then wait for approval.

## 25. Final Project Boundary

**CPU Benchmark v1.0 — Desktop Cross-platform / Offline / CPU-only**

- **OS:** macOS Ventura 13+, Ubuntu 22.04 LTS+, Windows 10+
- **Core/UI:** C++20 / Qt 6 / CMake
- **Workloads:** Sieve of Eratosthenes / Matrix Multiplication / SHA-256
- **Modes:** Quick / Standard / Stress
- **Tests:** Single-core / Multi-core
- **Results:** Raw metrics / median / history / CSV / JSON
- **Privacy:** No network / no telemetry / no accounts / no database

Implementation plan status: baseline planning document. No implementation has started merely by producing this document.

---

## 26. Methodology note: Standard duration recalculation

With the prescribed timed sections:

- 6 warm-ups × 3 seconds = 18 seconds.
- Single-core: 3 workloads × 3 runs × 15 seconds = 135 seconds.
- Multi-core: 3 workloads × 3 runs × 30 seconds = 270 seconds.
- Breaks between phases: approximately 30–60 seconds.
- Cooldowns between workloads: approximately 45 seconds.
- Setup, validation, and finalization: variable.

**Expected Standard duration:** approximately 8–9 minutes. The app must display an estimate before running and actual elapsed time afterward.

---

## 27. AI Coding Protocol

Before each milestone, the coding agent must reread this plan and identify the exact phase being requested.

For each milestone, report:

1. Files created.
2. Files modified.
3. Dependencies added.
4. Technical decisions made.
5. Build/test commands executed and their actual results.
6. Known issues.
7. Acceptance checklist status.
8. Next milestone proposal.

Do not proceed to the next milestone until human review/approval. If any plan change is needed, submit a concise change proposal stating the requirement, reason, impact on cross-platform fairness, and alternatives; wait for approval.

