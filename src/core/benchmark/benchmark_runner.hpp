#pragma once

#include <memory>
#include <string>
#include "core/benchmark/benchmark_config.hpp"
#include "core/benchmark/benchmark_result.hpp"
#include "core/benchmark/benchmark_state.hpp"
#include "core/benchmark/benchmark_timer.hpp"
#include "core/threading/cancellation_token.hpp"
#include "core/threading/worker_manager.hpp"

namespace cpu_benchmark::core::benchmark {

class BenchmarkRunner {
public:
    explicit BenchmarkRunner(BenchmarkConfig config = BenchmarkConfig::create_standard());
    ~BenchmarkRunner() = default;

    void set_config(const BenchmarkConfig& config) { config_ = config; }
    [[nodiscard]] const BenchmarkConfig& config() const noexcept { return config_; }

    /// Run benchmark session synchronously.
    /// UI/Caller can run this on a worker thread.
    [[nodiscard]] BenchmarkSessionResult run_session(
        threading::CancellationToken& cancellation_token,
        ProgressCallback progress_callback = nullptr
    );

    [[nodiscard]] BenchmarkState current_state() const noexcept { return current_state_; }

private:
    BenchmarkConfig config_;
    BenchmarkState current_state_{BenchmarkState::Idle};
    BenchmarkTimer total_session_timer_{};
    double total_estimated_duration_{0.0};

    bool execute_workload_lifecycle(
        workloads::IWorkload& workload,
        WorkloadResult& out_result,
        uint32_t multi_core_worker_count,
        threading::CancellationToken& cancellation_token,
        const ProgressCallback& progress_callback
    );

    bool cooperative_sleep(
        std::chrono::seconds duration,
        const std::string& phase_name,
        const std::string& workload_name,
        threading::CancellationToken& cancellation_token,
        const ProgressCallback& progress_callback
    );

    void notify_progress(
        const ProgressCallback& callback,
        BenchmarkState state,
        const std::string& workload_name,
        const std::string& phase,
        uint32_t current_run,
        uint32_t total_runs,
        const std::string& message
    );
};

} // namespace cpu_benchmark::core::benchmark
