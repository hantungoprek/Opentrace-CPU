#include <cassert>
#include <iostream>
#include "core/threading/worker_manager.hpp"
#include "core/workloads/sieve/sieve_workload.hpp"

using namespace cpu_benchmark::core;
using namespace cpu_benchmark::core::workloads::sieve;

void test_sieve_known_limits() {
    std::cout << "[Test] Running test_sieve_known_limits..." << std::endl;
    std::vector<uint8_t> buf(100'001);

    assert(SieveWorkload::compute_primes(0, buf) == 0);
    assert(SieveWorkload::compute_primes(1, buf) == 0);
    assert(SieveWorkload::compute_primes(2, buf) == 1);
    assert(SieveWorkload::compute_primes(10, buf) == 4);
    assert(SieveWorkload::compute_primes(100, buf) == 25);
    assert(SieveWorkload::compute_primes(1'000, buf) == 168);
    assert(SieveWorkload::compute_primes(10'000, buf) == 1'229);
    assert(SieveWorkload::compute_primes(100'000, buf) == 9'592);
    std::cout << "  Passed: All known prime counts matched perfectly." << std::endl;
}

void test_sieve_execution() {
    std::cout << "[Test] Running test_sieve_execution (small limit for test speed)..." << std::endl;
    // Use 1,000,000 for fast unit test execution
    SieveWorkload workload(1'000'000);
    threading::CancellationToken token;

    // Single-thread
    threading::WorkerManager single_worker(1);
    auto metric_single = single_worker.execute_run(workload, std::chrono::seconds(1), token, 1);
    assert(metric_single.validation_status == benchmark::ValidationStatus::Passed);
    assert(metric_single.raw_score > 0.0);
    std::cout << "  Passed: Sieve single-core throughput: " << metric_single.raw_score << " " << metric_single.unit << std::endl;

    // Multi-thread
    threading::WorkerManager multi_worker(2);
    auto metric_multi = multi_worker.execute_run(workload, std::chrono::seconds(1), token, 1);
    assert(metric_multi.validation_status == benchmark::ValidationStatus::Passed);
    assert(metric_multi.raw_score > 0.0);
    std::cout << "  Passed: Sieve multi-core throughput: " << metric_multi.raw_score << " " << metric_multi.unit << std::endl;
}

int main() {
    std::cout << "=== Unit Tests: Sieve of Eratosthenes (Phase 2) ===" << std::endl;
    test_sieve_known_limits();
    test_sieve_execution();
    std::cout << "All Sieve tests PASSED." << std::endl;
    return 0;
}
