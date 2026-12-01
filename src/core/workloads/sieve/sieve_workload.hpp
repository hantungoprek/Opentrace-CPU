#pragma once

#include <cstdint>
#include <memory>
#include <vector>
#include "core/workloads/workload_interface.hpp"

namespace cpu_benchmark::core::workloads::sieve {

class SieveWorkload : public IWorkload {
public:
    static constexpr uint64_t DEFAULT_LIMIT = 50'000'000ULL;
    static constexpr uint64_t KNOWN_PRIME_COUNT_50M = 3'001'134ULL;

    explicit SieveWorkload(uint64_t limit = DEFAULT_LIMIT);
    ~SieveWorkload() override = default;

    [[nodiscard]] std::string name() const override { return "Sieve of Eratosthenes"; }
    [[nodiscard]] std::string description() const override {
        return "Integer-oriented prime computation, memory indexing, and branching";
    }
    [[nodiscard]] std::string unit() const override { return "iterations/s"; }

    void prepare(uint32_t worker_count) override;
    benchmark::RunMetric run_worker(const WorkloadContext& context) override;
    [[nodiscard]] bool validate() override;
    void cleanup() override;

    [[nodiscard]] uint64_t limit() const noexcept { return limit_; }

    /// Helper static method to compute prime count for any limit (used in unit tests)
    static uint64_t compute_primes(uint64_t limit, std::vector<uint8_t>& buffer);

private:
    uint64_t limit_{DEFAULT_LIMIT};
    uint64_t expected_prime_count_{KNOWN_PRIME_COUNT_50M};
    uint32_t worker_count_{1};

    // Dedicated working buffer per worker to avoid false sharing and data races
    std::vector<std::vector<uint8_t>> worker_buffers_;
    std::vector<uint64_t> worker_completed_iterations_;
    std::vector<bool> worker_validation_results_;
};

} // namespace cpu_benchmark::core::workloads::sieve
