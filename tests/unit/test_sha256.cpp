#include <cassert>
#include <iostream>
#include "core/threading/worker_manager.hpp"
#include "core/workloads/sha256/sha256_workload.hpp"

using namespace cpu_benchmark::core;
using namespace cpu_benchmark::core::workloads::sha256;

void test_sha256_nist_vectors() {
    std::cout << "[Test] Running test_sha256_nist_vectors..." << std::endl;
    bool nist_ok = SHA256Workload::verify_nist_vectors();
    (void)nist_ok;
    assert(nist_ok);
    std::cout << "  Passed: All official NIST test vectors verified." << std::endl;
}

void test_sha256_execution() {
    std::cout << "[Test] Running test_sha256_execution..." << std::endl;
    // 256 KiB buffer for fast unit test
    SHA256Workload workload(256 * 1024);
    threading::CancellationToken token;

    threading::WorkerManager single_worker(1);
    auto metric_single = single_worker.execute_run(workload, std::chrono::seconds(1), token, 1);
    assert(metric_single.validation_status == benchmark::ValidationStatus::Passed);
    assert(metric_single.raw_score > 0.0);
    std::cout << "  Passed: SHA-256 single-core throughput: " << metric_single.raw_score << " " << metric_single.unit << std::endl;

    threading::WorkerManager multi_worker(2);
    auto metric_multi = multi_worker.execute_run(workload, std::chrono::seconds(1), token, 1);
    assert(metric_multi.validation_status == benchmark::ValidationStatus::Passed);
    assert(metric_multi.raw_score > 0.0);
    std::cout << "  Passed: SHA-256 multi-core throughput: " << metric_multi.raw_score << " " << metric_multi.unit << std::endl;
}

int main() {
    std::cout << "=== Unit Tests: SHA-256 (Phase 2) ===" << std::endl;
    test_sha256_nist_vectors();
    test_sha256_execution();
    std::cout << "All SHA-256 tests PASSED." << std::endl;
    return 0;
}
