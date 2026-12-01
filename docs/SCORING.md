# Scoring & Result Interpretation

## Primary Raw Metrics

CPU Benchmark prioritizes transparent, workload-specific raw metrics rather than an opaque composite number:

| Workload | Metric | Unit | Interpretation |
|---|---|---|---|
| **Sieve of Eratosthenes** | Throughput | `iterations/s` | Higher is better; reflects integer & memory subsystem speed. |
| **Matrix Multiplication (FP64)** | Floating-point throughput | `GFLOPS` | Higher is better; reflects FP64 execution & cache/SIMD efficiency. |
| **SHA-256** | Data throughput | `MB/s` | Higher is better; reflects bitwise & integer pipeline throughput. |

## Median-of-Three Policy (Standard Mode)

- Each workload in Standard Mode runs **3 measured repetitions** for Single-Core (1 worker) and **3 measured repetitions** for Multi-Core (all logical processors by default).
- The official reported score for each phase is the **median** of valid runs (`ValidationStatus::Passed`).
- Failed or cancelled runs are **never** replaced with zero and are excluded from official scoring.
- Individual run values, min, and max are preserved in the Results view, JSON report, and CSV export to expose run-to-run variance and thermal throttling effects.

## Single-Core vs. Multi-Core
- **Single-Core:** Uses exactly 1 dedicated compute worker. Reflects per-core IPC, clock boost, and cache latency.
- **Multi-Core:** Defaults to `std::thread::hardware_concurrency()`. Reflects parallel throughput, core scaling, and sustained power/thermal limits.

## Virtualization & Background Load
- Benchmarks run inside virtual machines are marked `[VM]` when detected and should not be directly compared against bare-metal results.
- High background CPU load (>30% prior to start) triggers a warning in the UI because competing OS processes reduce available CPU cycles.
