#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <string>

namespace cpu_benchmark::core::workloads::sha256 {

class SHA256 {
public:
    static constexpr size_t DIGEST_SIZE = 32;
    static constexpr size_t BLOCK_SIZE = 64;

    using Digest = std::array<uint8_t, DIGEST_SIZE>;

    SHA256();

    void reset();
    void update(const uint8_t* data, size_t length);
    void finalize(Digest& out_digest);

    /// Helper static method to hash a buffer in one call
    static Digest hash(const uint8_t* data, size_t length);

    /// Convert binary digest to hex string
    static std::string to_hex_string(const Digest& digest);

private:
    void transform(const uint8_t* block);

    std::array<uint32_t, 8> state_{};
    uint64_t count_{0}; // Bits count
    std::array<uint8_t, BLOCK_SIZE> buffer_{};
};

} // namespace cpu_benchmark::core::workloads::sha256
