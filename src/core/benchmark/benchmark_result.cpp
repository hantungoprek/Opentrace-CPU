#include "core/benchmark/benchmark_result.hpp"

#include <algorithm>
#include <vector>

namespace cpu_benchmark::core::benchmark {

std::string validation_status_to_string(ValidationStatus status) {
    switch (status) {
        case ValidationStatus::Passed:
            return "passed";
        case ValidationStatus::Failed:
            return "failed";
        case ValidationStatus::Incomplete:
            return "incomplete";
        case ValidationStatus::Cancelled:
            return "cancelled";
        default:
            return "unknown";
    }
}

double WorkloadResult::calculate_median(const std::vector<RunMetric>& runs) {
    std::vector<double> valid_scores;
    for (const auto& run : runs) {
        if (run.validation_status == ValidationStatus::Passed) {
            valid_scores.push_back(run.raw_score);
        }
    }

    if (valid_scores.empty()) {
        return 0.0;
    }

    std::sort(valid_scores.begin(), valid_scores.end());
    size_t n = valid_scores.size();
    if (n % 2 == 1) {
        return valid_scores[n / 2];
    } else {
        return (valid_scores[(n / 2) - 1] + valid_scores[n / 2]) / 2.0;
    }
}

double WorkloadResult::calculate_min(const std::vector<RunMetric>& runs) {
    double min_val = -1.0;
    for (const auto& run : runs) {
        if (run.validation_status == ValidationStatus::Passed) {
            if (min_val < 0.0 || run.raw_score < min_val) {
                min_val = run.raw_score;
            }
        }
    }
    return min_val < 0.0 ? 0.0 : min_val;
}

double WorkloadResult::calculate_max(const std::vector<RunMetric>& runs) {
    double max_val = 0.0;
    for (const auto& run : runs) {
        if (run.validation_status == ValidationStatus::Passed) {
            if (run.raw_score > max_val) {
                max_val = run.raw_score;
            }
        }
    }
    return max_val;
}

} // namespace cpu_benchmark::core::benchmark
