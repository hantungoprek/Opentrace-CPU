#pragma once

#include <cstdint>
#include <string>

namespace cpu_benchmark::core::system {

struct CPUInfo {
    std::string vendor{"Unavailable"};
    std::string model_name{"Unavailable"};
    std::string architecture{"Unavailable"};
    uint32_t logical_processors{0};
    std::string physical_cores{"Unavailable"}; // Can be number as string or "Unavailable"
    std::string base_frequency{"Unavailable"}; // Can be "X.XX GHz" or "Unavailable"
};

class CPUInfoProvider {
public:
    static CPUInfo get_cpu_info();
};

} // namespace cpu_benchmark::core::system
