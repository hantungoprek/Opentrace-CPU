#include <cassert>
#include <chrono>
#include <iostream>
#include <thread>
#include "core/benchmark/benchmark_result.hpp"
#include "core/benchmark/benchmark_timer.hpp"
#include "core/threading/cancellation_token.hpp"
#include "core/threading/worker_manager.hpp"
#include "core/workloads/workload_interface.hpp"

using namespace cpu_benchmark::core;

// Mock Workload for Core Testing
class MockWorkload : public workloads::IWorkload {
public:
    explicit MockWorkload(bool fail_validation = false)
        : fail_validation_(fail_validation) {}

    std::string name() const override { return "MockWorkload"; }
    std::string description() const override { return "Mock workload for core engine testing"; }
    std::string unit() const override { return "ops/s"; }

    void prepare(uint32_t worker_count) override {
        prepared_worker_count_ = worker_count;
        cleaned_up_ = false;
        total_ops_.store(0);
    }

    benchmark::RunMetric run_worker(const workloads::WorkloadContext& context) override {
        benchmark::RunMetric metric;
        metric.unit = unit();

        benchmark::BenchmarkTimer local_timer;
        local_timer.start();

        uint64_t ops = 0;
        while (!context.cancellation_token.is_cancelled()) {
            // Simulate work
            for (int i = 0; i < 1000; ++i) {
                volatile int x = i * 2;
                (void)x;
            }
            ++ops;

            if (local_timer.elapsed_nanoseconds() >= context.target_duration.count()) {
                break;
            }
        }
        local_timer.stop();

        total_ops_.fetch_add(ops);
        metric.elapsed_seconds = local_timer.elapsed_seconds();
        metric.raw_score = static_cast<double>(ops);
        metric.validation_status = benchmark::ValidationStatus::Passed;
        return metric;
    }

    bool validate() override {
        if (fail_validation_) {
            return false;
        }
        return total_ops_.load() > 0;
    }

    void cleanup() override {
        cleaned_up_ = true;
    }

    [[nodiscard]] bool is_cleaned_up() const { return cleaned_up_; }

private:
    bool fail_validation_{false};
    bool cleaned_up_{false};
    uint32_t prepared_worker_count_{0};
    std::atomic<uint64_t> total_ops_{0};
};

void test_benchmark_timer() {
    std::cout << "[Test] Running test_benchmark_timer..." << std::endl;
    benchmark::BenchmarkTimer timer;
    assert(!timer.is_running());
    assert(timer.elapsed_nanoseconds() == 0);

    timer.start();
    assert(timer.is_running());
    std::this_thread::sleep_for(std::chrono::milliseconds(50));
    timer.stop();
    assert(!timer.is_running());

    int64_t ms = timer.elapsed_milliseconds();
    double sec = timer.elapsed_seconds();
    (void)ms;
    (void)sec;
    assert(ms >= 45 && ms <= 150);
    assert(sec >= 0.045);

    timer.reset();
    assert(timer.elapsed_nanoseconds() == 0);
    std::cout << "  Passed: BenchmarkTimer functions accurately with steady_clock." << std::endl;
}

void test_cancellation_token() {
    std::cout << "[Test] Running test_cancellation_token..." << std::endl;
    threading::CancellationToken token;
    assert(!token.is_cancelled());

    token.request_cancel();
    assert(token.is_cancelled());

    token.reset();
    assert(!token.is_cancelled());
    std::cout << "  Passed: CancellationToken atomic state changes verified." << std::endl;
}

void test_result_median_calculation() {
    std::cout << "[Test] Running test_result_median_calculation..." << std::endl;
    using namespace benchmark;

    std::vector<RunMetric> runs_odd = {
        {1, 1.0, 100.0, "ops", ValidationStatus::Passed, ""},
        {2, 1.0, 300.0, "ops", ValidationStatus::Passed, ""},
        {3, 1.0, 200.0, "ops", ValidationStatus::Passed, ""}
    };
    assert(WorkloadResult::calculate_median(runs_odd) == 200.0);
    assert(WorkloadResult::calculate_min(runs_odd) == 100.0);
    assert(WorkloadResult::calculate_max(runs_odd) == 300.0);

    // Test with a failed run ignored from median
    std::vector<RunMetric> runs_with_fail = {
        {1, 1.0, 100.0, "ops", ValidationStatus::Passed, ""},
        {2, 1.0, 999.0, "ops", ValidationStatus::Failed, "Corrupted"},
        {3, 1.0, 200.0, "ops", ValidationStatus::Passed, ""}
    };
    // Only 100.0 and 200.0 are valid -> average is 150.0
    assert(WorkloadResult::calculate_median(runs_with_fail) == 150.0);
    std::cout << "  Passed: Median, min, and max calculations correct." << std::endl;
}

void test_worker_manager_single_thread() {
    std::cout << "[Test] Running test_worker_manager_single_thread..." << std::endl;
    threading::WorkerManager manager(1);
    assert(manager.worker_count() == 1);

    MockWorkload workload;
    threading::CancellationToken token;

    auto metric = manager.execute_run(workload, std::chrono::seconds(1), token, 1);
    assert(metric.validation_status == benchmark::ValidationStatus::Passed);
    assert(metric.raw_score > 0.0);
    assert(metric.elapsed_seconds >= 0.9);
    assert(workload.is_cleaned_up());
    std::cout << "  Passed: Single-thread execution succeeded (score: " << metric.raw_score << " ops)." << std::endl;
}

void test_worker_manager_multi_thread() {
    std::cout << "[Test] Running test_worker_manager_multi_thread..." << std::endl;
    threading::WorkerManager manager(4);
    assert(manager.worker_count() == 4);

    MockWorkload workload;
    threading::CancellationToken token;

    auto metric = manager.execute_run(workload, std::chrono::seconds(1), token, 1);
    assert(metric.validation_status == benchmark::ValidationStatus::Passed);
    assert(metric.raw_score > 0.0);
    assert(workload.is_cleaned_up());
    std::cout << "  Passed: Multi-thread execution (4 workers) succeeded (total: " 
              << metric.raw_score << " ops)." << std::endl;
}

void test_worker_manager_cancellation() {
    std::cout << "[Test] Running test_worker_manager_cancellation..." << std::endl;
    threading::WorkerManager manager(2);
    MockWorkload workload;
    threading::CancellationToken token;

    // Launch cancel after 100ms in separate thread
    std::thread cancel_thread([&]() {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
        token.request_cancel();
    });

    // Request run for 5 seconds, should stop early due to cancellation
    auto metric = manager.execute_run(workload, std::chrono::seconds(5), token, 1);
    cancel_thread.join();

    assert(metric.validation_status == benchmark::ValidationStatus::Cancelled);
    assert(metric.elapsed_seconds < 2.0); // Stopped early
    assert(workload.is_cleaned_up());
    std::cout << "  Passed: Cancellation successfully aborted execution safely." << std::endl;
}

void test_worker_manager_validation_failure() {
    std::cout << "[Test] Running test_worker_manager_validation_failure..." << std::endl;
    threading::WorkerManager manager(2);
    MockWorkload workload(true); // Intentionally fails validation
    threading::CancellationToken token;

    auto metric = manager.execute_run(workload, std::chrono::seconds(1), token, 1);
    assert(metric.validation_status == benchmark::ValidationStatus::Failed);
    assert(workload.is_cleaned_up());
    std::cout << "  Passed: Validation failure correctly detected and marked." << std::endl;
}

int main() {
    std::cout << "=== Unit Tests: Benchmark Core (Phase 1) ===" << std::endl;
    test_benchmark_timer();
    test_cancellation_token();
    test_result_median_calculation();
    test_worker_manager_single_thread();
    test_worker_manager_multi_thread();
    test_worker_manager_cancellation();
    test_worker_manager_validation_failure();
    std::cout << "All Benchmark Core tests PASSED." << std::endl;
    return 0;
}
