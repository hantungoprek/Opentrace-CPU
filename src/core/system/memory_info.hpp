#pragma once

#include <cstdint>
#include <string>

namespace cpu_benchmark::core::system {

struct MemoryInfo {
    uint64_t total_bytes{0};
    std::string total_formatted{"Unavailable"};
};

class MemoryInfoProvider {
public:
    static MemoryInfo get_memory_info();
};

} // namespace cpu_benchmark::core::system
