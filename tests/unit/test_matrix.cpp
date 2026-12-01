#include <cassert>
#include <cmath>
#include <iostream>
#include "core/threading/worker_manager.hpp"
#include "core/workloads/matrix/matrix_workload.hpp"

using namespace cpu_benchmark::core;
using namespace cpu_benchmark::core::workloads::matrix;

void test_matrix_manual_2x2() {
    std::cout << "[Test] Running test_matrix_manual_2x2..." << std::endl;
    // A = [1, 2; 3, 4], B = [5, 6; 7, 8]
    // C = [19, 22; 43, 50], Checksum = 134
    std::vector<double> a = {1.0, 2.0, 3.0, 4.0};
    std::vector<double> b = {5.0, 6.0, 7.0, 8.0};
    std::vector<double> c(4, 0.0);

    for (size_t i = 0; i < 2; ++i) {
        for (size_t k = 0; k < 2; ++k) {
            double a_ik = a[i * 2 + k];
            for (size_t j = 0; j < 2; ++j) {
                c[i * 2 + j] += a_ik * b[k * 2 + j];
            }
        }
    }

    assert(std::abs(c[0] - 19.0) < 1e-9);
    assert(std::abs(c[1] - 22.0) < 1e-9);
    assert(std::abs(c[2] - 43.0) < 1e-9);
    assert(std::abs(c[3] - 50.0) < 1e-9);
    assert(std::abs(MatrixWorkload::compute_checksum(c) - 134.0) < 1e-9);
    std::cout << "  Passed: 2x2 matrix multiplication and checksum verified." << std::endl;
}

void test_matrix_deterministic_generation() {
    std::cout << "[Test] Running test_matrix_deterministic_generation..." << std::endl;
    std::vector<double> m1, m2;
    MatrixWorkload::generate_deterministic_matrix(m1, 64, 0x12345);
    MatrixWorkload::generate_deterministic_matrix(m2, 64, 0x12345);
    assert(m1.size() == 64 * 64);
    assert(m1 == m2);
    std::cout << "  Passed: Deterministic matrix generation verified." << std::endl;
}

void test_matrix_execution() {
    std::cout << "[Test] Running test_matrix_execution..." << std::endl;
    // Dimension 128 for fast unit test
    MatrixWorkload workload(128);
    threading::CancellationToken token;

    threading::WorkerManager single_worker(1);
    auto metric_single = single_worker.execute_run(workload, std::chrono::seconds(1), token, 1);
    assert(metric_single.validation_status == benchmark::ValidationStatus::Passed);
    assert(metric_single.raw_score > 0.0);
    std::cout << "  Passed: Matrix single-core: " << metric_single.raw_score << " " << metric_single.unit << std::endl;

    threading::WorkerManager multi_worker(2);
    auto metric_multi = multi_worker.execute_run(workload, std::chrono::seconds(1), token, 1);
    assert(metric_multi.validation_status == benchmark::ValidationStatus::Passed);
    assert(metric_multi.raw_score > 0.0);
    std::cout << "  Passed: Matrix multi-core: " << metric_multi.raw_score << " " << metric_multi.unit << std::endl;
}

int main() {
    std::cout << "=== Unit Tests: Matrix Multiplication FP64 (Phase 2) ===" << std::endl;
    test_matrix_manual_2x2();
    test_matrix_deterministic_generation();
    test_matrix_execution();
    std::cout << "All Matrix tests PASSED." << std::endl;
    return 0;
}
