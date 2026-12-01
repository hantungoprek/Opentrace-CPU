#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace cpu_benchmark::core::benchmark {

enum class ValidationStatus {
    Passed,
    Failed,
    Incomplete,
    Cancelled
};

[[nodiscard]] std::string validation_status_to_string(ValidationStatus status);

struct RunMetric {
    uint32_t run_index{0};
    double elapsed_seconds{0.0};
    double raw_score{0.0};
    std::string unit{};
    ValidationStatus validation_status{ValidationStatus::Incomplete};
    std::string error_message{};
};

struct WorkloadResult {
    std::string workload_name{};
    std::string unit{};
    uint32_t multi_core_workers{1};
    std::vector<RunMetric> single_core_runs{};
    std::vector<RunMetric> multi_core_runs{};
    double single_core_median{0.0};
    double multi_core_median{0.0};
    ValidationStatus overall_status{ValidationStatus::Incomplete};

    [[nodiscard]] static double calculate_median(const std::vector<RunMetric>& runs);
    [[nodiscard]] static double calculate_min(const std::vector<RunMetric>& runs);
    [[nodiscard]] static double calculate_max(const std::vector<RunMetric>& runs);
};

struct BenchmarkSessionResult {
    std::string mode{"standard"};
    std::string timestamp{};
    double total_elapsed_seconds{0.0};
    WorkloadResult sieve_result{};
    WorkloadResult matrix_result{};
    WorkloadResult sha256_result{};
    ValidationStatus session_status{ValidationStatus::Incomplete};
};

} // namespace cpu_benchmark::core::benchmark
