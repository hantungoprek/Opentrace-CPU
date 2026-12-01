#include "core/workloads/sha256/sha256.hpp"

#include <bit>
#include <cstring>
#include <iomanip>
#include <sstream>

namespace cpu_benchmark::core::workloads::sha256 {

namespace {

constexpr std::array<uint32_t, 64> K_CONSTANTS = {
    0x428a2f98u, 0x71374491u, 0xb5c0fbcfu, 0xe9b5dba5u,
    0x3956c25bu, 0x59f111f1u, 0x923f82a4u, 0xab1c5ed5u,
    0xd807aa98u, 0x12835b01u, 0x243185beu, 0x550c7dc3u,
    0x72be5d74u, 0x80deb1feu, 0x9bdc06a7u, 0xc19bf174u,
    0xe49b69c1u, 0xefbe4786u, 0x0fc19dc6u, 0x240ca1ccu,
    0x2de92c6fu, 0x4a7484aau, 0x5cb0a9dcu, 0x76f988dau,
    0x983e5152u, 0xa831c66du, 0xb00327c8u, 0xbf597fc7u,
    0xc6e00bf3u, 0xd5a79147u, 0x06ca6351u, 0x14292967u,
    0x27b70a85u, 0x2e1b2138u, 0x4d2c6dfcu, 0x53380d13u,
    0x650a7354u, 0x766a0abbu, 0x81c2c92eu, 0x92722c85u,
    0xa2bfe8a1u, 0xa81a664bu, 0xc24b8b70u, 0xc76c51a3u,
    0xd192e819u, 0xd6990624u, 0xf40e3585u, 0x106aa070u,
    0x19a4c116u, 0x1e376c08u, 0x2748774cu, 0x34b0bcb5u,
    0x391c0cb3u, 0x4ed8aa4au, 0x5b9cca4fu, 0x682e6ff3u,
    0x748f82eeu, 0x78a5636fu, 0x84c87814u, 0x8cc70208u,
    0x90befffeu, 0xa4506cebu, 0xbef9a3f7u, 0xc67178f2u
};

inline uint32_t f_ch(uint32_t x, uint32_t y, uint32_t z) noexcept {
    return (x & y) ^ (~x & z);
}

inline uint32_t f_maj(uint32_t x, uint32_t y, uint32_t z) noexcept {
    return (x & y) ^ (x & z) ^ (y & z);
}

inline uint32_t f_ep0(uint32_t x) noexcept {
    return std::rotr(x, 2) ^ std::rotr(x, 13) ^ std::rotr(x, 22);
}

inline uint32_t f_ep1(uint32_t x) noexcept {
    return std::rotr(x, 6) ^ std::rotr(x, 11) ^ std::rotr(x, 25);
}

inline uint32_t f_sig0(uint32_t x) noexcept {
    return std::rotr(x, 7) ^ std::rotr(x, 18) ^ (x >> 3);
}

inline uint32_t f_sig1(uint32_t x) noexcept {
    return std::rotr(x, 17) ^ std::rotr(x, 19) ^ (x >> 10);
}

} // namespace

SHA256::SHA256() {
    reset();
}

void SHA256::reset() {
    state_[0] = 0x6a09e667u;
    state_[1] = 0xbb67ae85u;
    state_[2] = 0x3c6ef372u;
    state_[3] = 0xa54ff53au;
    state_[4] = 0x510e527fu;
    state_[5] = 0x9b05688cu;
    state_[6] = 0x1f83d9abu;
    state_[7] = 0x5be0cd19u;
    count_ = 0;
    buffer_.fill(0);
}

void SHA256::transform(const uint8_t* block) {
    std::array<uint32_t, 64> w{};

    for (size_t i = 0; i < 16; ++i) {
        size_t offset = i * 4;
        w[i] = (static_cast<uint32_t>(block[offset]) << 24) |
               (static_cast<uint32_t>(block[offset + 1]) << 16) |
               (static_cast<uint32_t>(block[offset + 2]) << 8) |
               (static_cast<uint32_t>(block[offset + 3]));
    }

    for (size_t i = 16; i < 64; ++i) {
        w[i] = f_sig1(w[i - 2]) + w[i - 7] + f_sig0(w[i - 15]) + w[i - 16];
    }

    uint32_t a = state_[0];
    uint32_t b = state_[1];
    uint32_t c = state_[2];
    uint32_t d = state_[3];
    uint32_t e = state_[4];
    uint32_t f = state_[5];
    uint32_t g = state_[6];
    uint32_t h = state_[7];

    for (size_t i = 0; i < 64; ++i) {
        uint32_t t1 = h + f_ep1(e) + f_ch(e, f, g) + K_CONSTANTS[i] + w[i];
        uint32_t t2 = f_ep0(a) + f_maj(a, b, c);
        h = g;
        g = f;
        f = e;
        e = d + t1;
        d = c;
        c = b;
        b = a;
        a = t1 + t2;
    }

    state_[0] += a;
    state_[1] += b;
    state_[2] += c;
    state_[3] += d;
    state_[4] += e;
    state_[5] += f;
    state_[6] += g;
    state_[7] += h;
}

void SHA256::update(const uint8_t* data, size_t length) {
    if (data == nullptr || length == 0) {
        return;
    }

    size_t buffer_index = static_cast<size_t>((count_ / 8) % BLOCK_SIZE);
    count_ += static_cast<uint64_t>(length) * 8;

    size_t data_offset = 0;
    if (buffer_index > 0) {
        size_t to_fill = BLOCK_SIZE - buffer_index;
        if (length < to_fill) {
            std::memcpy(buffer_.data() + buffer_index, data, length);
            return;
        }
        std::memcpy(buffer_.data() + buffer_index, data, to_fill);
        transform(buffer_.data());
        data_offset += to_fill;
    }

    while (data_offset + BLOCK_SIZE <= length) {
        transform(data + data_offset);
        data_offset += BLOCK_SIZE;
    }

    if (data_offset < length) {
        std::memcpy(buffer_.data(), data + data_offset, length - data_offset);
    }
}

void SHA256::finalize(Digest& out_digest) {
    uint64_t total_bits = count_;
    uint8_t pad_byte = 0x80;
    update(&pad_byte, 1);

    uint8_t zero = 0x00;
    while ((count_ / 8) % BLOCK_SIZE != 56) {
        update(&zero, 1);
    }

    std::array<uint8_t, 8> length_be{};
    for (int i = 0; i < 8; ++i) {
        length_be[static_cast<size_t>(i)] = static_cast<uint8_t>((total_bits >> ((7 - i) * 8)) & 0xFF);
    }
    update(length_be.data(), 8);

    for (size_t i = 0; i < 8; ++i) {
        out_digest[i * 4] = static_cast<uint8_t>((state_[i] >> 24) & 0xFF);
        out_digest[i * 4 + 1] = static_cast<uint8_t>((state_[i] >> 16) & 0xFF);
        out_digest[i * 4 + 2] = static_cast<uint8_t>((state_[i] >> 8) & 0xFF);
        out_digest[i * 4 + 3] = static_cast<uint8_t>(state_[i] & 0xFF);
    }
}

SHA256::Digest SHA256::hash(const uint8_t* data, size_t length) {
    SHA256 ctx;
    ctx.update(data, length);
    Digest d{};
    ctx.finalize(d);
    return d;
}

std::string SHA256::to_hex_string(const Digest& digest) {
    std::ostringstream oss;
    oss << std::hex << std::setfill('0');
    for (uint8_t b : digest) {
        oss << std::setw(2) << static_cast<int>(b);
    }
    return oss.str();
}

} // namespace cpu_benchmark::core::workloads::sha256
