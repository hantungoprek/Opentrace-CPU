#pragma once

#include <functional>
#include <string>

namespace cpu_benchmark::core::benchmark {

enum class BenchmarkState {
    Idle,
    Preparing,
    Warmup,
    Running,
    Validating,
    Completed,
    CancelRequested,
    Cancelled,
    Failed
};

[[nodiscard]] inline std::string benchmark_state_to_string(BenchmarkState state) {
    switch (state) {
        case BenchmarkState::Idle: return "Idle";
        case BenchmarkState::Preparing: return "Preparing";
        case BenchmarkState::Warmup: return "Warm-up";
        case BenchmarkState::Running: return "Running";
        case BenchmarkState::Validating: return "Validating";
        case BenchmarkState::Completed: return "Completed";
        case BenchmarkState::CancelRequested: return "Cancel Requested";
        case BenchmarkState::Cancelled: return "Cancelled";
        case BenchmarkState::Failed: return "Failed";
        default: return "Unknown";
    }
}

struct ProgressUpdate {
    BenchmarkState state{BenchmarkState::Idle};
    std::string current_workload{};
    std::string phase{}; // "Single-Core", "Multi-Core", "Warmup", "Break", "Cooldown"
    uint32_t current_run{0};
    uint32_t total_runs{0};
    double elapsed_total_seconds{0.0};
    double estimated_remaining_seconds{0.0};
    std::string status_message{};
};

using ProgressCallback = std::function<void(const ProgressUpdate&)>;

} // namespace cpu_benchmark::core::benchmark
