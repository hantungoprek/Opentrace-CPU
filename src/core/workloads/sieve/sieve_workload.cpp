#include "core/workloads/sieve/sieve_workload.hpp"

#include <algorithm>
#include "core/benchmark/benchmark_timer.hpp"

namespace cpu_benchmark::core::workloads::sieve {

SieveWorkload::SieveWorkload(uint64_t limit)
    : limit_(limit) {
    if (limit_ == DEFAULT_LIMIT) {
        expected_prime_count_ = KNOWN_PRIME_COUNT_50M;
    } else {
        // Precompute expected count for arbitrary limits in tests
        std::vector<uint8_t> temp_buf(limit_ + 1);
        expected_prime_count_ = compute_primes(limit_, temp_buf);
    }
}

void SieveWorkload::prepare(uint32_t worker_count) {
    worker_count_ = worker_count > 0 ? worker_count : 1;
    worker_buffers_.resize(worker_count_);
    worker_completed_iterations_.assign(worker_count_, 0);
    worker_validation_results_.assign(worker_count_, true);

    for (uint32_t i = 0; i < worker_count_; ++i) {
        worker_buffers_[i].resize(limit_ + 1, 1);
    }
}

uint64_t SieveWorkload::compute_primes(uint64_t limit, std::vector<uint8_t>& buffer) {
    if (limit < 2) {
        return 0;
    }

    std::fill(buffer.begin(), buffer.begin() + static_cast<std::ptrdiff_t>(limit + 1), static_cast<uint8_t>(1));
    buffer[0] = 0;
    buffer[1] = 0;

    for (uint64_t p = 2; p * p <= limit; ++p) {
        if (buffer[p]) {
            for (uint64_t multiple = p * p; multiple <= limit; multiple += p) {
                buffer[multiple] = 0;
            }
        }
    }

    uint64_t count = 0;
    for (uint64_t i = 2; i <= limit; ++i) {
        count += buffer[i];
    }
    return count;
}

benchmark::RunMetric SieveWorkload::run_worker(const WorkloadContext& context) {
    benchmark::RunMetric metric;
    metric.unit = unit();

    uint32_t wid = context.worker_id;
    if (wid >= worker_buffers_.size()) {
        metric.validation_status = benchmark::ValidationStatus::Failed;
        metric.error_message = "Invalid worker ID in SieveWorkload";
        return metric;
    }

    auto& buf = worker_buffers_[wid];
    uint64_t iterations = 0;
    bool worker_valid = true;

    benchmark::BenchmarkTimer timer;
    timer.start();

    while (!context.cancellation_token.is_cancelled()) {
        uint64_t primes = compute_primes(limit_, buf);

        if (primes != expected_prime_count_) {
            worker_valid = false;
            break;
        }

        ++iterations;

        if (timer.elapsed_nanoseconds() >= context.target_duration.count()) {
            break;
        }
    }
    timer.stop();

    worker_completed_iterations_[wid] = iterations;
    worker_validation_results_[wid] = worker_valid;

    metric.elapsed_seconds = timer.elapsed_seconds();
    if (metric.elapsed_seconds > 0.0) {
        metric.raw_score = static_cast<double>(iterations) / metric.elapsed_seconds;
    } else {
        metric.raw_score = 0.0;
    }

    if (context.cancellation_token.is_cancelled()) {
        metric.validation_status = benchmark::ValidationStatus::Cancelled;
    } else if (!worker_valid) {
        metric.validation_status = benchmark::ValidationStatus::Failed;
        metric.error_message = "Prime count mismatch during sieve execution.";
    } else {
        metric.validation_status = benchmark::ValidationStatus::Passed;
    }

    return metric;
}

bool SieveWorkload::validate() {
    for (uint32_t i = 0; i < worker_count_; ++i) {
        if (!worker_validation_results_[i] || worker_completed_iterations_[i] == 0) {
            return false;
        }
    }
    return true;
}

void SieveWorkload::cleanup() {
    worker_buffers_.clear();
    worker_buffers_.shrink_to_fit();
}

} // namespace cpu_benchmark::core::workloads::sieve
