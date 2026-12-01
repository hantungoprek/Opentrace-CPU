#include "core/benchmark/benchmark_runner.hpp"

#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <thread>
#include "core/workloads/matrix/matrix_workload.hpp"
#include "core/workloads/sha256/sha256_workload.hpp"
#include "core/workloads/sieve/sieve_workload.hpp"

namespace cpu_benchmark::core::benchmark {

namespace {

std::string get_current_iso_timestamp() {
    auto now = std::chrono::system_clock::now();
    std::time_t time_now = std::chrono::system_clock::to_time_t(now);
    std::tm tm_buf{};
#if defined(_WIN32)
    gmtime_s(&tm_buf, &time_now);
#else
    gmtime_r(&time_now, &tm_buf);
#endif
    std::ostringstream oss;
    oss << std::put_time(&tm_buf, "%Y-%m-%dT%H:%M:%SZ");
    return oss.str();
}

} // namespace

BenchmarkRunner::BenchmarkRunner(BenchmarkConfig config)
    : config_(config) {}

void BenchmarkRunner::notify_progress(
    const ProgressCallback& callback,
    BenchmarkState state,
    const std::string& workload_name,
    const std::string& phase,
    uint32_t current_run,
    uint32_t total_runs,
    const std::string& message
) {
    current_state_ = state;
    if (callback) {
        double elapsed = total_session_timer_.is_running() ? total_session_timer_.elapsed_seconds() : 0.0;
        double remaining = total_estimated_duration_ > elapsed ? total_estimated_duration_ - elapsed : 0.0;

        ProgressUpdate update{
            state,
            workload_name,
            phase,
            current_run,
            total_runs,
            elapsed,
            remaining,
            message
        };
        callback(update);
    }
}

bool BenchmarkRunner::cooperative_sleep(
    std::chrono::seconds duration,
    const std::string& phase_name,
    const std::string& workload_name,
    threading::CancellationToken& cancellation_token,
    const ProgressCallback& progress_callback
) {
    auto start = std::chrono::steady_clock::now();
    auto total_ms = std::chrono::duration_cast<std::chrono::milliseconds>(duration).count();

    while (true) {
        if (cancellation_token.is_cancelled()) {
            return false;
        }

        auto elapsed_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::steady_clock::now() - start
        ).count();

        if (elapsed_ms >= total_ms) {
            break;
        }

        int remaining_s = static_cast<int>((total_ms - elapsed_ms) / 1000) + 1;
        std::string msg = phase_name + " (" + std::to_string(remaining_s) + "s remaining)...";
        notify_progress(progress_callback, BenchmarkState::Running, workload_name, phase_name, 0, 0, msg);

        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }
    return true;
}

bool BenchmarkRunner::execute_workload_lifecycle(
    workloads::IWorkload& workload,
    WorkloadResult& out_result,
    uint32_t multi_core_worker_count,
    threading::CancellationToken& cancellation_token,
    const ProgressCallback& progress_callback
) {
    out_result.workload_name = workload.name();
    out_result.unit = workload.unit();
    out_result.multi_core_workers = multi_core_worker_count;

    threading::WorkerManager single_worker_mgr(1);
    threading::WorkerManager multi_worker_mgr(multi_core_worker_count);

    // Phase A: Single-Core Warmup (unscored)
    if (config_.warmup_seconds.count() > 0) {
        notify_progress(progress_callback, BenchmarkState::Warmup, workload.name(), "Single-Core Warmup", 0, config_.repeat_count, "Warming up single-core...");
        auto warmup_metric = single_worker_mgr.execute_run(workload, config_.warmup_seconds, cancellation_token, 0);
        if (cancellation_token.is_cancelled()) return false;
        if (warmup_metric.validation_status == ValidationStatus::Failed) {
            out_result.overall_status = ValidationStatus::Failed;
            return false;
        }
    }

    // Phase B: Single-Core Measured Runs
    out_result.single_core_runs.reserve(config_.repeat_count);
    for (uint32_t r = 1; r <= config_.repeat_count; ++r) {
        if (cancellation_token.is_cancelled()) return false;
        notify_progress(progress_callback, BenchmarkState::Running, workload.name(), "Single-Core", r, config_.repeat_count, "Running single-core benchmark...");
        auto run_metric = single_worker_mgr.execute_run(workload, config_.single_core_duration, cancellation_token, r);
        out_result.single_core_runs.push_back(run_metric);

        if (run_metric.validation_status != ValidationStatus::Passed) {
            out_result.overall_status = run_metric.validation_status;
            return false;
        }
    }

    // Break between single and multi-core phases
    if (config_.break_between_phases.count() > 0) {
        if (!cooperative_sleep(config_.break_between_phases, "Phase Break", workload.name(), cancellation_token, progress_callback)) {
            return false;
        }
    }

    // Phase C: Multi-Core Warmup (unscored)
    if (config_.warmup_seconds.count() > 0) {
        notify_progress(progress_callback, BenchmarkState::Warmup, workload.name(), "Multi-Core Warmup", 0, config_.repeat_count, "Warming up multi-core...");
        auto warmup_metric = multi_worker_mgr.execute_run(workload, config_.warmup_seconds, cancellation_token, 0);
        if (cancellation_token.is_cancelled()) return false;
        if (warmup_metric.validation_status == ValidationStatus::Failed) {
            out_result.overall_status = ValidationStatus::Failed;
            return false;
        }
    }

    // Phase D: Multi-Core Measured Runs
    out_result.multi_core_runs.reserve(config_.repeat_count);
    for (uint32_t r = 1; r <= config_.repeat_count; ++r) {
        if (cancellation_token.is_cancelled()) return false;
        notify_progress(progress_callback, BenchmarkState::Running, workload.name(), "Multi-Core", r, config_.repeat_count, "Running multi-core benchmark...");
        auto run_metric = multi_worker_mgr.execute_run(workload, config_.multi_core_duration, cancellation_token, r);
        out_result.multi_core_runs.push_back(run_metric);

        if (run_metric.validation_status != ValidationStatus::Passed) {
            out_result.overall_status = run_metric.validation_status;
            return false;
        }
    }

    // Phase E: Calculate Medians
    out_result.single_core_median = WorkloadResult::calculate_median(out_result.single_core_runs);
    out_result.multi_core_median = WorkloadResult::calculate_median(out_result.multi_core_runs);
    out_result.overall_status = ValidationStatus::Passed;
    return true;
}

BenchmarkSessionResult BenchmarkRunner::run_session(
    threading::CancellationToken& cancellation_token,
    ProgressCallback progress_callback
) {
    BenchmarkSessionResult session;
    session.mode = benchmark_mode_to_string(config_.mode);
    session.timestamp = get_current_iso_timestamp();

    total_estimated_duration_ = config_.estimate_total_duration_seconds();
    total_session_timer_.start();

    notify_progress(progress_callback, BenchmarkState::Preparing, "System", "Setup", 0, 0, "Initializing benchmark pipeline...");

    uint32_t multi_workers = config_.worker_count;
    if (multi_workers == 0) {
        multi_workers = std::thread::hardware_concurrency();
        if (multi_workers == 0) multi_workers = 1;
    }

    if (config_.mode == BenchmarkMode::Stress) {
        std::unique_ptr<workloads::IWorkload> stress_wl;
        WorkloadResult* target_res = &session.matrix_result;
        if (config_.stress_workload == "sieve") {
            stress_wl = std::make_unique<workloads::sieve::SieveWorkload>();
            target_res = &session.sieve_result;
        } else if (config_.stress_workload == "sha256") {
            stress_wl = std::make_unique<workloads::sha256::SHA256Workload>();
            target_res = &session.sha256_result;
        } else {
            stress_wl = std::make_unique<workloads::matrix::MatrixWorkload>();
            target_res = &session.matrix_result;
        }

        target_res->workload_name = stress_wl->name();
        target_res->unit = stress_wl->unit();
        target_res->multi_core_workers = multi_workers;

        threading::WorkerManager multi_mgr(multi_workers);
        if (config_.warmup_seconds.count() > 0) {
            notify_progress(progress_callback, BenchmarkState::Warmup, stress_wl->name(), "Stress Warmup", 0, 1, "Warming up for stress test...");
            auto warmup_metric = multi_mgr.execute_run(*stress_wl, config_.warmup_seconds, cancellation_token, 0);
            if (cancellation_token.is_cancelled() || warmup_metric.validation_status == ValidationStatus::Failed) {
                session.session_status = cancellation_token.is_cancelled() ? ValidationStatus::Cancelled : ValidationStatus::Failed;
                notify_progress(progress_callback, cancellation_token.is_cancelled() ? BenchmarkState::Cancelled : BenchmarkState::Failed,
                                stress_wl->name(), "Stress", 0, 0,
                                cancellation_token.is_cancelled() ? "Stress test cancelled." : "Stress warmup failed.");
                total_session_timer_.stop();
                session.total_elapsed_seconds = total_session_timer_.elapsed_seconds();
                return session;
            }
        }

        constexpr int64_t INTERVAL_SEC = 30;
        int64_t remaining_sec = config_.stress_duration.count();
        uint32_t total_intervals = static_cast<uint32_t>((remaining_sec + INTERVAL_SEC - 1) / INTERVAL_SEC);
        uint32_t interval_idx = 1;

        while (remaining_sec > 0 && !cancellation_token.is_cancelled()) {
            int64_t slice = std::min(remaining_sec, INTERVAL_SEC);
            notify_progress(progress_callback, BenchmarkState::Running, stress_wl->name(), "Stress Test",
                            interval_idx, total_intervals, "Running stress interval...");
            auto metric = multi_mgr.execute_run(*stress_wl, std::chrono::seconds(slice), cancellation_token, interval_idx);
            target_res->multi_core_runs.push_back(metric);

            if (metric.validation_status != ValidationStatus::Passed) {
                target_res->overall_status = metric.validation_status;
                session.session_status = metric.validation_status;
                notify_progress(progress_callback,
                                metric.validation_status == ValidationStatus::Cancelled ? BenchmarkState::Cancelled : BenchmarkState::Failed,
                                stress_wl->name(), "Stress", interval_idx, total_intervals,
                                metric.validation_status == ValidationStatus::Cancelled ? "Stress test cancelled." : "Stress interval failed.");
                total_session_timer_.stop();
                session.total_elapsed_seconds = total_session_timer_.elapsed_seconds();
                return session;
            }

            remaining_sec -= slice;
            ++interval_idx;
        }

        target_res->multi_core_median = WorkloadResult::calculate_median(target_res->multi_core_runs);
        target_res->overall_status = ValidationStatus::Passed;
        session.session_status = ValidationStatus::Passed;
        total_session_timer_.stop();
        session.total_elapsed_seconds = total_session_timer_.elapsed_seconds();
        notify_progress(progress_callback, BenchmarkState::Completed, stress_wl->name(), "Done", total_intervals, total_intervals, "Stress test completed.");
        return session;
    }

    struct WorkloadStep {
        bool enabled;
        std::unique_ptr<workloads::IWorkload> workload;
        WorkloadResult* result;
    };

    std::vector<WorkloadStep> steps;
    if (config_.run_sieve) {
        steps.push_back({true, std::make_unique<workloads::sieve::SieveWorkload>(), &session.sieve_result});
    }
    if (config_.run_matrix) {
        steps.push_back({true, std::make_unique<workloads::matrix::MatrixWorkload>(), &session.matrix_result});
    }
    if (config_.run_sha256) {
        steps.push_back({true, std::make_unique<workloads::sha256::SHA256Workload>(), &session.sha256_result});
    }

    for (size_t idx = 0; idx < steps.size(); ++idx) {
        auto& step = steps[idx];
        if (!execute_workload_lifecycle(*step.workload, *step.result, multi_workers, cancellation_token, progress_callback)) {
            if (cancellation_token.is_cancelled()) {
                notify_progress(progress_callback, BenchmarkState::Cancelled, step.workload->name(), "Cancelled", 0, 0, "Benchmark cancelled by user.");
                session.session_status = ValidationStatus::Cancelled;
            } else {
                notify_progress(progress_callback, BenchmarkState::Failed, step.workload->name(), "Failed", 0, 0, step.workload->name() + " benchmark failed.");
                session.session_status = ValidationStatus::Failed;
            }
            total_session_timer_.stop();
            session.total_elapsed_seconds = total_session_timer_.elapsed_seconds();
            return session;
        }

        if (idx + 1 < steps.size() && config_.cooldown_between_workloads.count() > 0) {
            if (!cooperative_sleep(config_.cooldown_between_workloads, "Workload Cooldown", "Cooling down", cancellation_token, progress_callback)) {
                notify_progress(progress_callback, BenchmarkState::Cancelled, "Cooldown", "Cancelled", 0, 0, "Benchmark cancelled during cooldown.");
                session.session_status = ValidationStatus::Cancelled;
                total_session_timer_.stop();
                session.total_elapsed_seconds = total_session_timer_.elapsed_seconds();
                return session;
            }
        }
    }

    // Validation State
    notify_progress(progress_callback, BenchmarkState::Validating, "All", "Validation", 0, 0, "Validating all benchmark outputs...");
    bool all_valid = !steps.empty();
    for (const auto& step : steps) {
        if (step.result->overall_status != ValidationStatus::Passed) {
            all_valid = false;
            break;
        }
    }

    total_session_timer_.stop();
    session.total_elapsed_seconds = total_session_timer_.elapsed_seconds();

    if (all_valid) {
        session.session_status = ValidationStatus::Passed;
        notify_progress(progress_callback, BenchmarkState::Completed, "All", "Done", 0, 0, "Benchmark completed successfully.");
    } else {
        session.session_status = ValidationStatus::Failed;
        notify_progress(progress_callback, BenchmarkState::Failed, "All", "Failed", 0, 0, "Benchmark validation failed.");
    }

    return session;
}

} // namespace cpu_benchmark::core::benchmark
