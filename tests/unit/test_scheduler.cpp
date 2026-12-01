#include <atomic>
#include <cassert>
#include <iostream>
#include <thread>
#include "core/benchmark/benchmark_config.hpp"
#include "core/benchmark/benchmark_runner.hpp"

using namespace cpu_benchmark::core::benchmark;
using namespace cpu_benchmark::core::threading;

void test_benchmark_config() {
    std::cout << "[Test] Running test_benchmark_config..." << std::endl;
    auto std_cfg = BenchmarkConfig::create_standard();
    (void)std_cfg;
    assert(std_cfg.mode == BenchmarkMode::Standard);
    assert(std_cfg.repeat_count == 3);
    assert(std_cfg.warmup_seconds.count() == 3);
    assert(std_cfg.single_core_duration.count() == 15);
    assert(std_cfg.multi_core_duration.count() == 30);
    assert(std_cfg.estimate_total_duration_seconds() > 400.0); // ~8-9 min

    auto quick_cfg = BenchmarkConfig::create_quick();
    (void)quick_cfg;
    assert(quick_cfg.mode == BenchmarkMode::Quick);
    assert(quick_cfg.repeat_count == 1);
    assert(quick_cfg.single_core_duration.count() == 10);
    assert(quick_cfg.multi_core_duration.count() == 10);

    auto stress_cfg = BenchmarkConfig::create_stress(std::chrono::seconds(600));
    (void)stress_cfg;
    assert(stress_cfg.mode == BenchmarkMode::Stress);
    assert(stress_cfg.stress_duration.count() == 600);
    std::cout << "  Passed: Config presets and duration formulas verified." << std::endl;
}

void test_full_pipeline_fast() {
    std::cout << "[Test] Running test_full_pipeline_fast..." << std::endl;
    auto cfg = BenchmarkConfig::create_fast_test_config();
    BenchmarkRunner runner(cfg);
    CancellationToken token;

    std::atomic<int> progress_updates_count{0};
    bool saw_preparing = false;
    bool saw_warmup = false;
    bool saw_running = false;
    bool saw_completed = false;

    auto result = runner.run_session(token, [&](const ProgressUpdate& update) {
        progress_updates_count.fetch_add(1);
        if (update.state == BenchmarkState::Preparing) saw_preparing = true;
        if (update.state == BenchmarkState::Warmup) saw_warmup = true;
        if (update.state == BenchmarkState::Running) saw_running = true;
        if (update.state == BenchmarkState::Completed) saw_completed = true;
    });

    assert(result.session_status == ValidationStatus::Passed);
    assert(saw_preparing);
    assert(saw_warmup);
    assert(saw_running);
    assert(saw_completed);

    // Verify all 3 workloads completed and have positive scores
    assert(result.sieve_result.single_core_median > 0.0);
    assert(result.sieve_result.multi_core_median > 0.0);
    assert(result.matrix_result.single_core_median > 0.0);
    assert(result.matrix_result.multi_core_median > 0.0);
    assert(result.sha256_result.single_core_median > 0.0);
    assert(result.sha256_result.multi_core_median > 0.0);

    assert(result.total_elapsed_seconds > 0.0);
    assert(!result.timestamp.empty());

    std::cout << "  Passed: Pipeline executed Sieve (" << result.sieve_result.single_core_median 
              << " / " << result.sieve_result.multi_core_median << " iter/s), Matrix ("
              << result.matrix_result.single_core_median << " / " << result.matrix_result.multi_core_median << " GFLOPS), SHA-256 ("
              << result.sha256_result.single_core_median << " / " << result.sha256_result.multi_core_median << " MB/s)." << std::endl;
}

void test_pipeline_cancellation() {
    std::cout << "[Test] Running test_pipeline_cancellation..." << std::endl;
    // Configure longer runs so we can cancel safely
    BenchmarkConfig cfg;
    cfg.mode = BenchmarkMode::Standard;
    cfg.warmup_seconds = std::chrono::seconds(5);
    cfg.single_core_duration = std::chrono::seconds(5);
    cfg.multi_core_duration = std::chrono::seconds(5);
    cfg.repeat_count = 3;
    cfg.worker_count = 2;

    BenchmarkRunner runner(cfg);
    CancellationToken token;

    std::thread cancel_thread([&]() {
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
        token.request_cancel();
    });

    auto result = runner.run_session(token, nullptr);
    cancel_thread.join();

    assert(result.session_status == ValidationStatus::Cancelled);
    assert(result.total_elapsed_seconds < 3.0); // Aborted early
    assert(runner.current_state() == BenchmarkState::Cancelled);
    std::cout << "  Passed: Pipeline cancellation cleanly stopped scheduler." << std::endl;
}

int main() {
    std::cout << "=== Unit Tests: Scheduler & Pipeline (Phase 3) ===" << std::endl;
    test_benchmark_config();
    test_full_pipeline_fast();
    test_pipeline_cancellation();
    std::cout << "All Scheduler tests PASSED." << std::endl;
    return 0;
}
