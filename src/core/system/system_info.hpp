#pragma once

#include "core/system/cpu_features.hpp"
#include "core/system/cpu_info.hpp"
#include "core/system/memory_info.hpp"
#include "core/system/os_info.hpp"

namespace cpu_benchmark::core::system {

struct SystemSummary {
    OSInfo os;
    CPUInfo cpu;
    MemoryInfo memory;
    CPUFeatures features;
};

class SystemInfo {
public:
    static SystemSummary get_summary() {
        return {
            OSInfoProvider::get_os_info(),
            CPUInfoProvider::get_cpu_info(),
            MemoryInfoProvider::get_memory_info(),
            CPUFeaturesProvider::detect_features()
        };
    }
};

} // namespace cpu_benchmark::core::system
