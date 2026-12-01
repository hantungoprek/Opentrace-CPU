#include "core/workloads/matrix/matrix_workload.hpp"

#include <cmath>
#include <numeric>
#include "core/benchmark/benchmark_timer.hpp"

namespace cpu_benchmark::core::workloads::matrix {

MatrixWorkload::MatrixWorkload(size_t dimension)
    : dimension_(dimension > 0 ? dimension : DEFAULT_DIMENSION) {}

void MatrixWorkload::generate_deterministic_matrix(std::vector<double>& matrix, size_t dim, uint64_t seed) {
    matrix.resize(dim * dim);
    uint64_t state = seed;
    for (size_t i = 0; i < dim * dim; ++i) {
        state = state * 6364136223846793005ULL + 1442695040888963407ULL;
        // Normalized float in (0.0, 1.0]
        double val = static_cast<double>((state >> 32) + 1) / 4294967297.0;
        matrix[i] = val;
    }
}

double MatrixWorkload::compute_checksum(const std::vector<double>& matrix) {
    double sum = 0.0;
    for (double val : matrix) {
        sum += val;
    }
    return sum;
}

void MatrixWorkload::prepare(uint32_t worker_count) {
    worker_count_ = worker_count > 0 ? worker_count : 1;

    // Seeds fixed for cross-platform determinism
    constexpr uint64_t SEED_A = 0x123456789ABCDEF0ULL;
    constexpr uint64_t SEED_B = 0xFEDCBA9876543210ULL;

    generate_deterministic_matrix(matrix_a_, dimension_, SEED_A);
    generate_deterministic_matrix(matrix_b_, dimension_, SEED_B);

    worker_c_matrices_.resize(worker_count_);
    worker_iterations_.assign(worker_count_, 0);
    worker_validation_results_.assign(worker_count_, true);
    worker_checksums_.assign(worker_count_, 0.0);

    for (uint32_t i = 0; i < worker_count_; ++i) {
        worker_c_matrices_[i].assign(dimension_ * dimension_, 0.0);
    }
}

benchmark::RunMetric MatrixWorkload::run_worker(const WorkloadContext& context) {
    benchmark::RunMetric metric;
    metric.unit = unit();

    uint32_t wid = context.worker_id;
    if (wid >= worker_c_matrices_.size()) {
        metric.validation_status = benchmark::ValidationStatus::Failed;
        metric.error_message = "Invalid worker ID in MatrixWorkload";
        return metric;
    }

    auto& mat_c = worker_c_matrices_[wid];
    const size_t n = dimension_;
    const double* const __restrict ptr_a = matrix_a_.data();
    const double* const __restrict ptr_b = matrix_b_.data();
    double* const __restrict ptr_c = mat_c.data();

    // 2 * N^3 operations per multiplication
    const double flops_per_iteration = 2.0 * static_cast<double>(n) * static_cast<double>(n) * static_cast<double>(n);

    uint64_t iterations = 0;
    double final_checksum = 0.0;

    benchmark::BenchmarkTimer timer;
    timer.start();

    while (!context.cancellation_token.is_cancelled()) {
        // Zero out output matrix for each iteration
        std::fill(mat_c.begin(), mat_c.end(), 0.0);

        // Cache-friendly ikj matrix multiplication
        for (size_t i = 0; i < n; ++i) {
            size_t row_i = i * n;
            for (size_t k = 0; k < n; ++k) {
                double a_ik = ptr_a[row_i + k];
                size_t row_k = k * n;
                for (size_t j = 0; j < n; ++j) {
                    ptr_c[row_i + j] += a_ik * ptr_b[row_k + j];
                }
            }
        }

        // Compute checksum of C to ensure computation is not optimized away
        final_checksum = compute_checksum(mat_c);
        volatile double sink = final_checksum;
        (void)sink;

        ++iterations;

        if (timer.elapsed_nanoseconds() >= context.target_duration.count()) {
            break;
        }
    }
    timer.stop();

    worker_iterations_[wid] = iterations;
    worker_checksums_[wid] = final_checksum;

    // Check validity of computed floating point numbers
    bool is_valid = (iterations > 0) &&
                    !std::isnan(final_checksum) &&
                    !std::isinf(final_checksum) &&
                    (final_checksum > 0.0);

    worker_validation_results_[wid] = is_valid;

    metric.elapsed_seconds = timer.elapsed_seconds();
    if (metric.elapsed_seconds > 0.0) {
        double total_flops = static_cast<double>(iterations) * flops_per_iteration;
        metric.raw_score = total_flops / metric.elapsed_seconds / 1e9; // GFLOPS
    } else {
        metric.raw_score = 0.0;
    }

    if (context.cancellation_token.is_cancelled()) {
        metric.validation_status = benchmark::ValidationStatus::Cancelled;
    } else if (!is_valid) {
        metric.validation_status = benchmark::ValidationStatus::Failed;
        metric.error_message = "Numerical floating-point validation failed.";
    } else {
        metric.validation_status = benchmark::ValidationStatus::Passed;
    }

    return metric;
}

bool MatrixWorkload::validate() {
    if (worker_count_ == 0) return false;

    double reference_checksum = worker_checksums_[0];
    for (uint32_t i = 0; i < worker_count_; ++i) {
        if (!worker_validation_results_[i] || worker_iterations_[i] == 0) {
            return false;
        }
        // Verify cross-worker numerical consistency within floating point tolerance
        double diff = std::abs(worker_checksums_[i] - reference_checksum);
        if (diff > 1e-4) {
            return false;
        }
    }
    return true;
}

void MatrixWorkload::cleanup() {
    matrix_a_.clear();
    matrix_a_.shrink_to_fit();
    matrix_b_.clear();
    matrix_b_.shrink_to_fit();
    worker_c_matrices_.clear();
    worker_c_matrices_.shrink_to_fit();
}

} // namespace cpu_benchmark::core::workloads::matrix
