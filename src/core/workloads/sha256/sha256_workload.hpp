#pragma once

#include <cstdint>
#include <string>
#include <vector>
#include "core/workloads/sha256/sha256.hpp"
#include "core/workloads/workload_interface.hpp"

namespace cpu_benchmark::core::workloads::sha256 {

class SHA256Workload : public IWorkload {
public:
    static constexpr size_t DEFAULT_BUFFER_SIZE = 1024 * 1024; // 1 MiB

    explicit SHA256Workload(size_t buffer_size = DEFAULT_BUFFER_SIZE);
    ~SHA256Workload() override = default;

    [[nodiscard]] std::string name() const override { return "SHA-256"; }
    [[nodiscard]] std::string description() const override {
        return "Integer and bitwise hashing throughput (message schedule, bit rotations, compression)";
    }
    [[nodiscard]] std::string unit() const override { return "MB/s"; }

    void prepare(uint32_t worker_count) override;
    benchmark::RunMetric run_worker(const WorkloadContext& context) override;
    [[nodiscard]] bool validate() override;
    void cleanup() override;

    [[nodiscard]] size_t buffer_size() const noexcept { return buffer_size_; }

    /// Helper static method to generate deterministic synthetic buffer
    static void generate_synthetic_buffer(std::vector<uint8_t>& buffer, size_t size);

    /// Helper static method to run NIST test vectors
    static bool verify_nist_vectors();

private:
    size_t buffer_size_{DEFAULT_BUFFER_SIZE};
    uint32_t worker_count_{1};

    // Deterministic 1 MiB buffer shared for read-only hashing
    std::vector<uint8_t> synthetic_buffer_;
    SHA256::Digest expected_digest_{};

    std::vector<uint64_t> worker_completed_hashes_;
    std::vector<bool> worker_validation_results_;
    std::vector<SHA256::Digest> worker_last_digests_;
};

} // namespace cpu_benchmark::core::workloads::sha256
