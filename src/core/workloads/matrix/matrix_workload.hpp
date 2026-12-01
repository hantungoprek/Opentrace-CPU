#pragma once

#include <cstdint>
#include <vector>
#include "core/workloads/workload_interface.hpp"

namespace cpu_benchmark::core::workloads::matrix {

class MatrixWorkload : public IWorkload {
public:
    static constexpr size_t DEFAULT_DIMENSION = 512;

    explicit MatrixWorkload(size_t dimension = DEFAULT_DIMENSION);
    ~MatrixWorkload() override = default;

    [[nodiscard]] std::string name() const override { return "Matrix Multiplication"; }
    [[nodiscard]] std::string description() const override {
        return "FP64 double-precision floating-point throughput, cache locality, and vectorization";
    }
    [[nodiscard]] std::string unit() const override { return "GFLOPS"; }

    void prepare(uint32_t worker_count) override;
    benchmark::RunMetric run_worker(const WorkloadContext& context) override;
    [[nodiscard]] bool validate() override;
    void cleanup() override;

    [[nodiscard]] size_t dimension() const noexcept { return dimension_; }

    /// Deterministic input initialization
    static void generate_deterministic_matrix(std::vector<double>& matrix, size_t dim, uint64_t seed);

    /// Compute checksum of matrix for validation
    static double compute_checksum(const std::vector<double>& matrix);

private:
    size_t dimension_{DEFAULT_DIMENSION};
    uint32_t worker_count_{1};

    // Shared input matrices (read-only during compute)
    std::vector<double> matrix_a_;
    std::vector<double> matrix_b_;

    // Per-worker output buffers or row-partitioned matrices
    std::vector<std::vector<double>> worker_c_matrices_;
    std::vector<uint64_t> worker_iterations_;
    std::vector<bool> worker_validation_results_;
    std::vector<double> worker_checksums_;
};

} // namespace cpu_benchmark::core::workloads::matrix
