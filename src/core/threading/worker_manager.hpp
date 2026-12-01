#pragma once

#include <chrono>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>
#include "core/benchmark/benchmark_result.hpp"
#include "core/benchmark/benchmark_timer.hpp"
#include "core/threading/cancellation_token.hpp"
#include "core/workloads/workload_interface.hpp"

namespace cpu_benchmark::core::threading {

class WorkerManager {
public:
    explicit WorkerManager(uint32_t worker_count = 1);
    ~WorkerManager() = default;

    void set_worker_count(uint32_t count);
    [[nodiscard]] uint32_t worker_count() const noexcept { return worker_count_; }

    /// Run a workload for specified duration with the configured worker count.
    /// Handles warm-up, thread synchronization, exceptions, timing, and validation.
    [[nodiscard]] benchmark::RunMetric execute_run(
        workloads::IWorkload& workload,
        std::chrono::seconds duration,
        CancellationToken& cancellation_token,
        uint32_t run_index = 1
    );

private:
    uint32_t worker_count_{1};
};

} // namespace cpu_benchmark::core::threading
