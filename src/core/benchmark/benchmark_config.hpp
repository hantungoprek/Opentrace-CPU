#pragma once

#include <chrono>
#include <cstdint>
#include <string>

namespace cpu_benchmark::core::benchmark {

enum class BenchmarkMode {
    Quick,
    Standard,
    Stress
};

[[nodiscard]] inline std::string benchmark_mode_to_string(BenchmarkMode mode) {
    switch (mode) {
        case BenchmarkMode::Quick: return "quick";
        case BenchmarkMode::Standard: return "standard";
        case BenchmarkMode::Stress: return "stress";
        default: return "unknown";
    }
}

struct BenchmarkConfig {
    BenchmarkMode mode{BenchmarkMode::Standard};
    std::chrono::seconds warmup_seconds{3};
    std::chrono::seconds single_core_duration{15};
    std::chrono::seconds multi_core_duration{30};
    uint32_t repeat_count{3};
    std::chrono::seconds break_between_phases{10};
    std::chrono::seconds cooldown_between_workloads{15};
    uint32_t worker_count{0}; // 0 = automatic (hardware_concurrency)
    std::chrono::seconds stress_duration{600}; // 10 minutes default for stress
    bool run_sieve{true};
    bool run_matrix{true};
    bool run_sha256{true};
    std::string stress_workload{"matrix"}; // "sieve", "matrix", or "sha256"

    [[nodiscard]] static BenchmarkConfig create_standard() {
        BenchmarkConfig cfg;
        cfg.mode = BenchmarkMode::Standard;
        cfg.warmup_seconds = std::chrono::seconds(3);
        cfg.single_core_duration = std::chrono::seconds(15);
        cfg.multi_core_duration = std::chrono::seconds(30);
        cfg.repeat_count = 3;
        cfg.break_between_phases = std::chrono::seconds(10);
        cfg.cooldown_between_workloads = std::chrono::seconds(15);
        cfg.worker_count = 0;
        return cfg;
    }

    [[nodiscard]] static BenchmarkConfig create_quick() {
        BenchmarkConfig cfg;
        cfg.mode = BenchmarkMode::Quick;
        cfg.warmup_seconds = std::chrono::seconds(2);
        cfg.single_core_duration = std::chrono::seconds(10);
        cfg.multi_core_duration = std::chrono::seconds(10);
        cfg.repeat_count = 1;
        cfg.break_between_phases = std::chrono::seconds(2);
        cfg.cooldown_between_workloads = std::chrono::seconds(3);
        cfg.worker_count = 0;
        return cfg;
    }

    [[nodiscard]] static BenchmarkConfig create_stress(std::chrono::seconds duration) {
        BenchmarkConfig cfg;
        cfg.mode = BenchmarkMode::Stress;
        cfg.warmup_seconds = std::chrono::seconds(3);
        cfg.stress_duration = duration;
        cfg.repeat_count = 1;
        cfg.worker_count = 0;
        return cfg;
    }

    /// Fast configuration for unit tests
    [[nodiscard]] static BenchmarkConfig create_fast_test_config() {
        BenchmarkConfig cfg;
        cfg.mode = BenchmarkMode::Quick;
        cfg.warmup_seconds = std::chrono::seconds(1);
        cfg.single_core_duration = std::chrono::seconds(1);
        cfg.multi_core_duration = std::chrono::seconds(1);
        cfg.repeat_count = 1;
        cfg.break_between_phases = std::chrono::seconds(0);
        cfg.cooldown_between_workloads = std::chrono::seconds(0);
        cfg.worker_count = 2;
        return cfg;
    }

    [[nodiscard]] double estimate_total_duration_seconds() const {
        if (mode == BenchmarkMode::Stress) {
            return static_cast<double>(warmup_seconds.count() + stress_duration.count());
        }
        int selected_count = (run_sieve ? 1 : 0) + (run_matrix ? 1 : 0) + (run_sha256 ? 1 : 0);
        if (selected_count == 0) return 0.0;
        double single = static_cast<double>(single_core_duration.count() * repeat_count);
        double multi = static_cast<double>(multi_core_duration.count() * repeat_count);
        double warmup = static_cast<double>(warmup_seconds.count() * 2); // 1 for single, 1 for multi
        double breaks = static_cast<double>(break_between_phases.count());
        double per_workload = single + multi + warmup + breaks;
        double cooldowns = static_cast<double>(cooldown_between_workloads.count() * (selected_count - 1));
        return (per_workload * selected_count) + cooldowns;
    }
};

} // namespace cpu_benchmark::core::benchmark
