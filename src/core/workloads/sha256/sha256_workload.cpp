#include "core/workloads/sha256/sha256_workload.hpp"

#include <cstring>
#include "core/benchmark/benchmark_timer.hpp"

namespace cpu_benchmark::core::workloads::sha256 {

SHA256Workload::SHA256Workload(size_t buffer_size)
    : buffer_size_(buffer_size > 0 ? buffer_size : DEFAULT_BUFFER_SIZE) {}

void SHA256Workload::generate_synthetic_buffer(std::vector<uint8_t>& buffer, size_t size) {
    buffer.resize(size);
    uint32_t state = 0x12345678u;
    for (size_t i = 0; i < size; ++i) {
        state = state * 1664525u + 1013904223u;
        buffer[i] = static_cast<uint8_t>(state >> 24);
    }
}

bool SHA256Workload::verify_nist_vectors() {
    // Vector 1: Empty string
    auto d1 = SHA256::hash(nullptr, 0);
    if (SHA256::to_hex_string(d1) != "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855") {
        return false;
    }

    // Vector 2: "abc"
    const char* str2 = "abc";
    auto d2 = SHA256::hash(reinterpret_cast<const uint8_t*>(str2), 3);
    if (SHA256::to_hex_string(d2) != "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad") {
        return false;
    }

    // Vector 3: "abcdbcdecdefdefgefghfghighijhijkijkljklmklmnlmnomnopnopq"
    const char* str3 = "abcdbcdecdefdefgefghfghighijhijkijkljklmklmnlmnomnopnopq";
    auto d3 = SHA256::hash(reinterpret_cast<const uint8_t*>(str3), std::strlen(str3));
    if (SHA256::to_hex_string(d3) != "248d6a61d20638b8e5c026930c3e6039a33ce45964ff21a7f6ecedd419db06c1") {
        return false;
    }

    return true;
}

void SHA256Workload::prepare(uint32_t worker_count) {
    worker_count_ = worker_count > 0 ? worker_count : 1;

    generate_synthetic_buffer(synthetic_buffer_, buffer_size_);
    expected_digest_ = SHA256::hash(synthetic_buffer_.data(), synthetic_buffer_.size());

    worker_completed_hashes_.assign(worker_count_, 0);
    worker_validation_results_.assign(worker_count_, true);
    worker_last_digests_.assign(worker_count_, SHA256::Digest{});
}

benchmark::RunMetric SHA256Workload::run_worker(const WorkloadContext& context) {
    benchmark::RunMetric metric;
    metric.unit = unit();

    uint32_t wid = context.worker_id;
    if (wid >= worker_count_) {
        metric.validation_status = benchmark::ValidationStatus::Failed;
        metric.error_message = "Invalid worker ID in SHA256Workload";
        return metric;
    }

    const uint8_t* const data_ptr = synthetic_buffer_.data();
    const size_t data_len = synthetic_buffer_.size();
    const double mb_per_buffer = static_cast<double>(data_len) / (1024.0 * 1024.0);

    uint64_t hashes = 0;
    SHA256::Digest current_digest{};
    bool worker_valid = true;

    benchmark::BenchmarkTimer timer;
    timer.start();

    while (!context.cancellation_token.is_cancelled()) {
        current_digest = SHA256::hash(data_ptr, data_len);

        if (current_digest != expected_digest_) {
            worker_valid = false;
            break;
        }

        // Prevent dead-code elimination
        volatile uint8_t sink = current_digest[0];
        (void)sink;

        ++hashes;

        if (timer.elapsed_nanoseconds() >= context.target_duration.count()) {
            break;
        }
    }
    timer.stop();

    worker_completed_hashes_[wid] = hashes;
    worker_validation_results_[wid] = worker_valid;
    worker_last_digests_[wid] = current_digest;

    metric.elapsed_seconds = timer.elapsed_seconds();
    if (metric.elapsed_seconds > 0.0) {
        // MB/s throughput
        metric.raw_score = (static_cast<double>(hashes) * mb_per_buffer) / metric.elapsed_seconds;
    } else {
        metric.raw_score = 0.0;
    }

    if (context.cancellation_token.is_cancelled()) {
        metric.validation_status = benchmark::ValidationStatus::Cancelled;
    } else if (!worker_valid) {
        metric.validation_status = benchmark::ValidationStatus::Failed;
        metric.error_message = "Digest mismatch during SHA-256 execution.";
    } else {
        metric.validation_status = benchmark::ValidationStatus::Passed;
    }

    return metric;
}

bool SHA256Workload::validate() {
    if (!verify_nist_vectors()) {
        return false;
    }

    for (uint32_t i = 0; i < worker_count_; ++i) {
        if (!worker_validation_results_[i] || worker_completed_hashes_[i] == 0) {
            return false;
        }
        if (worker_last_digests_[i] != expected_digest_) {
            return false;
        }
    }
    return true;
}

void SHA256Workload::cleanup() {
    synthetic_buffer_.clear();
    synthetic_buffer_.shrink_to_fit();
}

} // namespace cpu_benchmark::core::workloads::sha256
