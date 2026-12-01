#include "core/system/cpu_features.hpp"

#include <numeric>
#include <sstream>

#if defined(__x86_64__) || defined(_M_X64) || defined(__i386__) || defined(_M_IX86)
#if defined(_MSC_VER)
#include <intrin.h>
#else
#include <cpuid.h>
#endif
#endif

#if defined(__APPLE__)
#include <sys/sysctl.h>
#endif

#if defined(__linux__) && (defined(__arm__) || defined(__aarch64__))
#include <sys/auxv.h>
#include <asm/hwcap.h>
#endif

namespace cpu_benchmark::core::system {

std::vector<std::string> CPUFeatures::to_feature_list() const {
    std::vector<std::string> list;
    if (has_sse) list.push_back("SSE");
    if (has_sse2) list.push_back("SSE2");
    if (has_sse3) list.push_back("SSE3");
    if (has_ssse3) list.push_back("SSSE3");
    if (has_sse4_1) list.push_back("SSE4.1");
    if (has_sse4_2) list.push_back("SSE4.2");
    if (has_avx) list.push_back("AVX");
    if (has_avx2) list.push_back("AVX2");
    if (has_avx512f) list.push_back("AVX-512F");
    if (has_aesni) list.push_back("AES-NI");
    if (has_neon) list.push_back("NEON");
    if (has_arm_aes) list.push_back("ARM-AES");
    if (has_arm_sha256) list.push_back("ARM-SHA256");
    return list;
}

std::string CPUFeatures::to_string() const {
    auto list = to_feature_list();
    if (list.empty()) {
        return "None detected";
    }
    std::ostringstream oss;
    for (size_t i = 0; i < list.size(); ++i) {
        if (i > 0) oss << ", ";
        oss << list[i];
    }
    return oss.str();
}

#if defined(__x86_64__) || defined(_M_X64) || defined(__i386__) || defined(_M_IX86)
static void run_cpuid(int cpu_info[4], int func, int subfunc = 0) {
#if defined(_MSC_VER)
    __cpuidex(cpu_info, func, subfunc);
#else
    __cpuid_count(func, subfunc, cpu_info[0], cpu_info[1], cpu_info[2], cpu_info[3]);
#endif
}
#endif

CPUFeatures CPUFeaturesProvider::detect_features() {
    CPUFeatures features;

#if defined(__x86_64__) || defined(_M_X64) || defined(__i386__) || defined(_M_IX86)
    int info[4] = {0, 0, 0, 0};
    run_cpuid(info, 0);
    int nIds = info[0];

    if (nIds >= 1) {
        run_cpuid(info, 1);
        int ecx = info[2];
        int edx = info[3];

        features.has_sse = (edx & (1 << 25)) != 0;
        features.has_sse2 = (edx & (1 << 26)) != 0;
        features.has_sse3 = (ecx & (1 << 0)) != 0;
        features.has_ssse3 = (ecx & (1 << 9)) != 0;
        features.has_sse4_1 = (ecx & (1 << 19)) != 0;
        features.has_sse4_2 = (ecx & (1 << 20)) != 0;
        features.has_aesni = (ecx & (1 << 25)) != 0;
        features.has_avx = (ecx & (1 << 28)) != 0;
    }

    if (nIds >= 7) {
        run_cpuid(info, 7, 0);
        int ebx = info[1];
        features.has_avx2 = (ebx & (1 << 5)) != 0;
        features.has_avx512f = (ebx & (1 << 16)) != 0;
    }
#elif defined(__aarch64__) || defined(__arm64__)
    features.has_neon = true; // Baseline for AArch64

#if defined(__APPLE__)
    auto check_apple_feature = [](const char* name) -> bool {
        int val = 0;
        size_t size = sizeof(val);
        if (sysctlbyname(name, &val, &size, nullptr, 0) == 0) {
            return val != 0;
        }
        return false;
    };
    features.has_neon = check_apple_feature("hw.optional.neon") || true;
    features.has_arm_aes = check_apple_feature("hw.optional.arm.FEAT_AES");
    features.has_arm_sha256 = check_apple_feature("hw.optional.arm.FEAT_SHA256");
#elif defined(__linux__) && defined(AT_HWCAP)
    unsigned long hwcaps = getauxval(AT_HWCAP);
#if defined(HWCAP_AES)
    features.has_arm_aes = (hwcaps & HWCAP_AES) != 0;
#endif
#if defined(HWCAP_SHA2)
    features.has_arm_sha256 = (hwcaps & HWCAP_SHA2) != 0;
#endif
#endif

#endif

    return features;
}

} // namespace cpu_benchmark::core::system
