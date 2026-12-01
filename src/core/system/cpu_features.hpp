#pragma once

#include <string>
#include <vector>

namespace cpu_benchmark::core::system {

struct CPUFeatures {
    bool has_sse{false};
    bool has_sse2{false};
    bool has_sse3{false};
    bool has_ssse3{false};
    bool has_sse4_1{false};
    bool has_sse4_2{false};
    bool has_avx{false};
    bool has_avx2{false};
    bool has_avx512f{false};
    bool has_aesni{false};
    bool has_neon{false};
    bool has_arm_aes{false};
    bool has_arm_sha256{false};

    [[nodiscard]] std::vector<std::string> to_feature_list() const;
    [[nodiscard]] std::string to_string() const;
};

class CPUFeaturesProvider {
public:
    static CPUFeatures detect_features();
};

} // namespace cpu_benchmark::core::system
