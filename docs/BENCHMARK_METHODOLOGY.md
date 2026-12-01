# Benchmark Methodology (Profile v1.0)

## Overview

CPU Benchmark v1.0 measures CPU compute performance using three deterministic, in-memory synthetic workloads with zero disk or network I/O during timed execution.

## Workloads

### 1. Sieve of Eratosthenes (`SieveWorkload`)
- **Purpose:** Integer computation, array indexing, branch behavior, and memory access.
- **Limit:** `50,000,000`
- **Validation:** Exact prime count verified against known reference (`3,001,134` primes up to 50,000,000).
- **Multi-Core Strategy:** Each worker operates on an independent pre-allocated buffer to avoid data races and false sharing.
- **Metric:** `iterations/s`

### 2. Matrix Multiplication (`MatrixWorkload`)
- **Purpose:** Double-precision (`FP64` / `double`) floating-point throughput, cache locality, and compiler vectorization.
- **Dimensions:** `512 × 512`
- **Input:** Deterministically seeded using a fixed 64-bit LCG (`SEED_A = 0x123456789ABCDEF0`, `SEED_B = 0xFEDCBA9876543210`).
- **Operation Count:** $2N^3$ FLOP per matrix multiplication ($2 \times 512^3 \approx 2.684 \times 10^8$ FLOP).
- **Validation:** Numerical validity (`!isnan`, `!isinf`, positive checksum) and cross-worker checksum consistency within `1e-4` tolerance.
- **Metric:** `GFLOPS`

### 3. SHA-256 Hashing (`SHA256Workload`)
- **Purpose:** Integer/bitwise throughput (rotations, shifts, XOR, message schedule, compression rounds).
- **Standard:** Portable C++20 implementation conforming to NIST FIPS 180-4.
- **Input:** `1 MiB` deterministic synthetic buffer prepared outside the timed section.
- **Validation:** Standard NIST test vectors (empty string, `"abc"`, and 56-byte vector) plus per-worker digest comparison against precomputed reference digest.
- **Metric:** `MB/s`

## Execution Modes

| Mode | Warm-up | Single-Core | Multi-Core | Repeats | Phase Break | Cooldown | Official Score |
|---|---|---|---|---|---|---|---|
| **Standard** | 3s | 15s × 3 | 30s × 3 | 3 | 10s | 15s | Yes (Median of 3) |
| **Quick** | 2s | 10s × 1 | 10s × 1 | 1 | 2s | 3s | No (Informational) |
| **Stress** | 3s | N/A | 10/20/30 min (30s slices) | 1 | N/A | N/A | No (Sustained observation) |

## Timing Integrity
- All timing uses `std::chrono::steady_clock` (monotonic clock).
- Buffer allocations, deterministic seeding, and worker thread spawning occur outside timed sections.
- Warm-up runs are strictly excluded from measured scores.
- Cooperative cancellation (`CancellationToken`) stops workers cleanly at safe checkpoints without forced thread termination.
