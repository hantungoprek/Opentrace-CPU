#include "core/system/memory_info.hpp"

#include <cstdio>
#include <fstream>
#include <string>

#if defined(__APPLE__)
#include <sys/sysctl.h>
#elif defined(__linux__)
#include <unistd.h>
#elif defined(_WIN32)
#include <windows.h>
#endif

namespace cpu_benchmark::core::system {

namespace {

std::string format_bytes_to_gb(uint64_t bytes) {
    if (bytes == 0) {
        return "Unavailable";
    }
    double gb = static_cast<double>(bytes) / (1024.0 * 1024.0 * 1024.0);
    char buf[32];
    std::snprintf(buf, sizeof(buf), "%.1f GB", gb);
    return std::string(buf);
}

} // namespace

MemoryInfo MemoryInfoProvider::get_memory_info() {
    MemoryInfo info;

#if defined(__APPLE__)
    uint64_t memsize = 0;
    size_t size = sizeof(memsize);
    if (sysctlbyname("hw.memsize", &memsize, &size, nullptr, 0) == 0 && memsize > 0) {
        info.total_bytes = memsize;
        info.total_formatted = format_bytes_to_gb(memsize);
    }
#elif defined(__linux__)
    std::ifstream meminfo("/proc/meminfo");
    if (meminfo.is_open()) {
        std::string line;
        while (std::getline(meminfo, line)) {
            if (line.rfind("MemTotal:", 0) == 0) {
                // e.g. MemTotal:       16384000 kB
                std::string sub = line.substr(9);
                auto start = sub.find_first_not_of(" \t");
                if (start != std::string::npos) {
                    uint64_t kb = std::stoull(sub.substr(start));
                    info.total_bytes = kb * 1024;
                    info.total_formatted = format_bytes_to_gb(info.total_bytes);
                }
                break;
            }
        }
    }
#elif defined(_WIN32)
    MEMORYSTATUSEX mem_status;
    mem_status.dwLength = sizeof(mem_status);
    if (GlobalMemoryStatusEx(&mem_status)) {
        info.total_bytes = mem_status.ullTotalPhys;
        info.total_formatted = format_bytes_to_gb(info.total_bytes);
    }
#endif

    return info;
}

} // namespace cpu_benchmark::core::system
