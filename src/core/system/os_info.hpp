#pragma once

#include <string>

namespace cpu_benchmark::core::system {

struct OSInfo {
    std::string name{"Unavailable"};
    std::string version{"Unavailable"};
    std::string build{"Unavailable"};
    std::string architecture{"Unavailable"};
    bool is_virtualized{false};
};

class OSInfoProvider {
public:
    static OSInfo get_os_info();
};

} // namespace cpu_benchmark::core::system
