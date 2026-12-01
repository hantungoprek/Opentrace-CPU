#pragma once

#include <chrono>
#include <cstdint>
#include <string>
#include "core/benchmark/benchmark_result.hpp"
#include "core/threading/cancellation_token.hpp"

namespace cpu_benchmark::core::workloads {

struct WorkloadContext {
    uint32_t worker_id{0};
    uint32_t total_workers{1};
    std::chrono::nanoseconds target_duration{0};
    const threading::CancellationToken& cancellation_token;
};

class IWorkload {
public:
    virtual ~IWorkload() = default;

    [[nodiscard]] virtual std::string name() const = 0;
    [[nodiscard]] virtual std::string description() const = 0;
    [[nodiscard]] virtual std::string unit() const = 0;

    /// Allocate buffers, generate deterministic inputs. Outside timed section.
    virtual void prepare(uint32_t worker_count) = 0;

    /// Execute timed workload on designated worker thread.
    virtual benchmark::RunMetric run_worker(const WorkloadContext& context) = 0;

    /// Post-run validation of computed outputs against known reference.
    [[nodiscard]] virtual bool validate() = 0;

    /// Free resources and reset state.
    virtual void cleanup() = 0;
};

} // namespace cpu_benchmark::core::workloads
