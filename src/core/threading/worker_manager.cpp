#include "core/threading/worker_manager.hpp"

#include <atomic>
#include <exception>
#include <thread>
#include <vector>

namespace cpu_benchmark::core::threading {

WorkerManager::WorkerManager(uint32_t worker_count)
    : worker_count_(worker_count > 0 ? worker_count : 1) {}

void WorkerManager::set_worker_count(uint32_t count) {
    worker_count_ = count > 0 ? count : 1;
}

benchmark::RunMetric WorkerManager::execute_run(
    workloads::IWorkload& workload,
    std::chrono::seconds duration,
    CancellationToken& cancellation_token,
    uint32_t run_index
) {
    benchmark::RunMetric result;
    result.run_index = run_index;
    result.unit = workload.unit();

    if (cancellation_token.is_cancelled()) {
        result.validation_status = benchmark::ValidationStatus::Cancelled;
        result.error_message = "Execution cancelled before start.";
        return result;
    }

    // Step 1: Prepare workload outside timed section
    try {
        workload.prepare(worker_count_);
    } catch (const std::exception& e) {
        result.validation_status = benchmark::ValidationStatus::Failed;
        result.error_message = std::string("Workload preparation failed: ") + e.what();
        return result;
    }

    std::vector<std::thread> workers;
    workers.reserve(worker_count_);
    std::vector<benchmark::RunMetric> worker_metrics(worker_count_);
    std::vector<std::exception_ptr> worker_exceptions(worker_count_, nullptr);

    std::atomic<bool> start_flag{false};
    std::atomic<uint32_t> ready_counter{0};

    auto target_duration_ns = std::chrono::duration_cast<std::chrono::nanoseconds>(duration);

    // Step 2: Spawn workers
    for (uint32_t i = 0; i < worker_count_; ++i) {
        workers.emplace_back([&, i]() {
            ready_counter.fetch_add(1, std::memory_order_relaxed);

            // Wait for simultaneous start signal
            while (!start_flag.load(std::memory_order_acquire)) {
                if (cancellation_token.is_cancelled()) {
                    return;
                }
                std::this_thread::yield();
            }

            workloads::WorkloadContext context{
                i,
                worker_count_,
                target_duration_ns,
                cancellation_token
            };

            try {
                worker_metrics[i] = workload.run_worker(context);
            } catch (...) {
                worker_exceptions[i] = std::current_exception();
            }
        });
    }

    // Wait until all workers are ready
    while (ready_counter.load(std::memory_order_relaxed) < worker_count_) {
        std::this_thread::yield();
    }

    // Step 3: Start timer and release workers
    benchmark::BenchmarkTimer timer;
    timer.start();
    start_flag.store(true, std::memory_order_release);

    // Step 4: Wait for all workers to complete
    for (auto& w : workers) {
        if (w.joinable()) {
            w.join();
        }
    }
    timer.stop();

    result.elapsed_seconds = timer.elapsed_seconds();

    // Step 5: Check cancellation and exceptions
    if (cancellation_token.is_cancelled()) {
        result.validation_status = benchmark::ValidationStatus::Cancelled;
        result.error_message = "Execution cancelled by user.";
        workload.cleanup();
        return result;
    }

    for (uint32_t i = 0; i < worker_count_; ++i) {
        if (worker_exceptions[i]) {
            result.validation_status = benchmark::ValidationStatus::Failed;
            result.error_message = "Worker thread threw an unhandled exception.";
            workload.cleanup();
            return result;
        }
        if (worker_metrics[i].validation_status == benchmark::ValidationStatus::Failed) {
            result.validation_status = benchmark::ValidationStatus::Failed;
            result.error_message = worker_metrics[i].error_message;
            workload.cleanup();
            return result;
        }
    }

    // Step 6: Validate computed outputs
    bool is_valid = false;
    try {
        is_valid = workload.validate();
    } catch (const std::exception& e) {
        result.validation_status = benchmark::ValidationStatus::Failed;
        result.error_message = std::string("Workload validation exception: ") + e.what();
        workload.cleanup();
        return result;
    }

    if (!is_valid) {
        result.validation_status = benchmark::ValidationStatus::Failed;
        result.error_message = "Workload correctness validation failed.";
        workload.cleanup();
        return result;
    }

    // Step 7: Aggregate raw scores
    double total_score = 0.0;
    for (const auto& metric : worker_metrics) {
        total_score += metric.raw_score;
    }

    result.raw_score = total_score;
    result.validation_status = benchmark::ValidationStatus::Passed;

    // Step 8: Cleanup
    workload.cleanup();

    return result;
}

} // namespace cpu_benchmark::core::threading
