#include <cstring>
#include <iomanip>
#include <iostream>
#include "core/benchmark/benchmark_config.hpp"
#include "core/benchmark/benchmark_runner.hpp"
#include "core/system/system_info.hpp"

namespace {
constexpr const char* APP_NAME = "CPU Benchmark";
constexpr const char* APP_VERSION = "1.0.0";
constexpr const char* PROFILE_VERSION = "1.0";

void print_system_summary() {
    auto summary = cpu_benchmark::core::system::SystemInfo::get_summary();

    std::cout << "[System Information]" << std::endl;
    std::cout << "  OS Name          : " << summary.os.name << std::endl;
    std::cout << "  OS Version       : " << summary.os.version << std::endl;
    std::cout << "  OS Build         : " << summary.os.build << std::endl;
    std::cout << "  OS Architecture  : " << summary.os.architecture << std::endl;
    std::cout << "  Virtualized      : " << (summary.os.is_virtualized ? "Yes" : "No") << std::endl;

    std::cout << "\n[CPU Information]" << std::endl;
    std::cout << "  Model            : " << summary.cpu.model_name << std::endl;
    std::cout << "  Vendor           : " << summary.cpu.vendor << std::endl;
    std::cout << "  Architecture     : " << summary.cpu.architecture << std::endl;
    std::cout << "  Logical Cores    : " << summary.cpu.logical_processors << std::endl;
    std::cout << "  Physical Cores   : " << summary.cpu.physical_cores << std::endl;
    std::cout << "  Base Frequency   : " << summary.cpu.base_frequency << std::endl;

    std::cout << "\n[Memory Information]" << std::endl;
    std::cout << "  Total RAM        : " << summary.memory.total_formatted << std::endl;

    std::cout << "\n[Detected Features]" << std::endl;
    std::cout << "  Instructions     : " << summary.features.to_string() << std::endl;
}

void run_benchmark_cli(const cpu_benchmark::core::benchmark::BenchmarkConfig& config) {
    using namespace cpu_benchmark::core::benchmark;
    using namespace cpu_benchmark::core::threading;

    std::cout << "\n>>> Starting " << benchmark_mode_to_string(config.mode) << " benchmark session..." << std::endl;
    std::cout << ">>> Estimated duration: ~" << std::fixed << std::setprecision(1) 
              << (config.estimate_total_duration_seconds() / 60.0) << " minutes." << std::endl;

    BenchmarkRunner runner(config);
    CancellationToken token;

    auto progress_callback = [](const ProgressUpdate& update) {
        if (update.state == BenchmarkState::Running || update.state == BenchmarkState::Warmup) {
            std::cout << "\r[" << benchmark_state_to_string(update.state) << "] "
                      << update.current_workload << " (" << update.phase << ") "
                      << "Elapsed: " << std::fixed << std::setprecision(1) << update.elapsed_total_seconds << "s "
                      << "| " << update.status_message << "          " << std::flush;
        } else if (update.state == BenchmarkState::Preparing || update.state == BenchmarkState::Validating) {
            std::cout << "\n[" << benchmark_state_to_string(update.state) << "] " << update.status_message << std::endl;
        }
    };

    auto result = runner.run_session(token, progress_callback);

    std::cout << "\n\n========================================" << std::endl;
    std::cout << "           BENCHMARK RESULTS" << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << "Session Status : " << validation_status_to_string(result.session_status) << std::endl;
    std::cout << "Total Elapsed  : " << std::fixed << std::setprecision(2) << result.total_elapsed_seconds << " seconds" << std::endl;

    std::cout << "\n1. Sieve of Eratosthenes:" << std::endl;
    std::cout << "   Single-Core Median : " << result.sieve_result.single_core_median << " " << result.sieve_result.unit << std::endl;
    std::cout << "   Multi-Core Median  : " << result.sieve_result.multi_core_median << " " << result.sieve_result.unit 
              << " (" << result.sieve_result.multi_core_workers << " workers)" << std::endl;

    std::cout << "\n2. Matrix Multiplication (FP64):" << std::endl;
    std::cout << "   Single-Core Median : " << result.matrix_result.single_core_median << " " << result.matrix_result.unit << std::endl;
    std::cout << "   Multi-Core Median  : " << result.matrix_result.multi_core_median << " " << result.matrix_result.unit 
              << " (" << result.matrix_result.multi_core_workers << " workers)" << std::endl;

    std::cout << "\n3. SHA-256 Hashing:" << std::endl;
    std::cout << "   Single-Core Median : " << result.sha256_result.single_core_median << " " << result.sha256_result.unit << std::endl;
    std::cout << "   Multi-Core Median  : " << result.sha256_result.multi_core_median << " " << result.sha256_result.unit 
              << " (" << result.sha256_result.multi_core_workers << " workers)" << std::endl;
    std::cout << "========================================\n" << std::endl;
}

} // namespace

int main(int argc, char* argv[]) {
    std::cout << "========================================" << std::endl;
    std::cout << APP_NAME << " v" << APP_VERSION << " (Profile v" << PROFILE_VERSION << ")" << std::endl;
    std::cout << "Standardized Desktop CPU Benchmark" << std::endl;
    std::cout << "========================================\n" << std::endl;

    print_system_summary();

    if (argc > 1) {
        if (std::strcmp(argv[1], "--quick") == 0) {
            run_benchmark_cli(cpu_benchmark::core::benchmark::BenchmarkConfig::create_quick());
            return 0;
        } else if (std::strcmp(argv[1], "--standard") == 0) {
            run_benchmark_cli(cpu_benchmark::core::benchmark::BenchmarkConfig::create_standard());
            return 0;
        } else if (std::strcmp(argv[1], "--help") == 0 || std::strcmp(argv[1], "-h") == 0) {
            std::cout << "\nUsage: cpu_benchmark_cli [option]\n"
                      << "  --quick     Run quick informational benchmark (~1-2 min)\n"
                      << "  --standard  Run official standard benchmark (~8-9 min)\n"
                      << "  --info      Display system hardware information\n"
                      << "  --help      Show this help message\n" << std::endl;
            return 0;
        }
    }

    std::cout << "\nTip: Run with '--quick' to start a quick benchmark test or '--standard' for official mode." << std::endl;
    return 0;
}
