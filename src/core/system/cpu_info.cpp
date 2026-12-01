#include "core/system/cpu_info.hpp"

#include <array>
#include <fstream>
#include <sstream>
#include <thread>

#if defined(__APPLE__)
#include <sys/sysctl.h>
#elif defined(__linux__)
#include <unistd.h>
#elif defined(_WIN32)
#include <windows.h>
#endif

namespace cpu_benchmark::core::system {

namespace {

#if defined(__APPLE__)
std::string get_sysctl_string(const char* name) {
    size_t size = 0;
    if (sysctlbyname(name, nullptr, &size, nullptr, 0) == 0 && size > 0) {
        std::string result(size, '\0');
        if (sysctlbyname(name, result.data(), &size, nullptr, 0) == 0) {
            while (!result.empty() && (result.back() == '\0' || result.back() == '\n' || result.back() == '\r')) {
                result.pop_back();
            }
            return result.empty() ? "Unavailable" : result;
        }
    }
    return "Unavailable";
}

int64_t get_sysctl_int64(const char* name) {
    int64_t val = 0;
    size_t size = sizeof(val);
    if (sysctlbyname(name, &val, &size, nullptr, 0) == 0) {
        return val;
    }
    // Try int32_t fallback
    int32_t val32 = 0;
    size = sizeof(val32);
    if (sysctlbyname(name, &val32, &size, nullptr, 0) == 0) {
        return val32;
    }
    return -1;
}
#endif

} // namespace

CPUInfo CPUInfoProvider::get_cpu_info() {
    CPUInfo info;

#if defined(__APPLE__)
    info.model_name = get_sysctl_string("machdep.cpu.brand_string");
    info.vendor = get_sysctl_string("machdep.cpu.vendor");
    if (info.vendor == "Unavailable") {
#if defined(__aarch64__) || defined(__arm64__)
        info.vendor = "Apple";
#endif
    }

#if defined(__x86_64__)
    info.architecture = "x86_64";
#elif defined(__aarch64__) || defined(__arm64__)
    info.architecture = "arm64";
#else
    info.architecture = "Unavailable";
#endif

    int64_t logical = get_sysctl_int64("hw.logicalcpu");
    if (logical > 0) {
        info.logical_processors = static_cast<uint32_t>(logical);
    } else {
        info.logical_processors = std::thread::hardware_concurrency();
    }

    int64_t physical = get_sysctl_int64("hw.physicalcpu");
    if (physical > 0) {
        info.physical_cores = std::to_string(physical);
    } else {
        info.physical_cores = "Unavailable";
    }

    int64_t freq_hz = get_sysctl_int64("hw.cpufrequency");
    if (freq_hz > 0) {
        double ghz = static_cast<double>(freq_hz) / 1e9;
        char buf[32];
        std::snprintf(buf, sizeof(buf), "%.2f GHz", ghz);
        info.base_frequency = buf;
    } else {
        info.base_frequency = "Unavailable";
    }

#elif defined(__linux__)
    std::ifstream cpuinfo("/proc/cpuinfo");
    if (cpuinfo.is_open()) {
        std::string line;
        while (std::getline(cpuinfo, line)) {
            if (line.rfind("model name", 0) == 0 && info.model_name == "Unavailable") {
                auto pos = line.find(':');
                if (pos != std::string::npos) {
                    info.model_name = line.substr(pos + 2);
                }
            } else if (line.rfind("vendor_id", 0) == 0 && info.vendor == "Unavailable") {
                auto pos = line.find(':');
                if (pos != std::string::npos) {
                    info.vendor = line.substr(pos + 2);
                }
            } else if (line.rfind("cpu cores", 0) == 0 && info.physical_cores == "Unavailable") {
                auto pos = line.find(':');
                if (pos != std::string::npos) {
                    info.physical_cores = line.substr(pos + 2);
                }
            } else if (line.rfind("cpu MHz", 0) == 0 && info.base_frequency == "Unavailable") {
                auto pos = line.find(':');
                if (pos != std::string::npos) {
                    double mhz = std::stod(line.substr(pos + 2));
                    char buf[32];
                    std::snprintf(buf, sizeof(buf), "%.2f GHz", mhz / 1000.0);
                    info.base_frequency = buf;
                }
            }
        }
    }

#if defined(__x86_64__)
    info.architecture = "x86_64";
#elif defined(__aarch64__)
    info.architecture = "arm64";
#else
    info.architecture = "Unavailable";
#endif

    long nproc = sysconf(_SC_NPROCESSORS_ONLN);
    if (nproc > 0) {
        info.logical_processors = static_cast<uint32_t>(nproc);
    } else {
        info.logical_processors = std::thread::hardware_concurrency();
    }

#elif defined(_WIN32)
    HKEY hKey;
    if (RegOpenKeyExA(HKEY_LOCAL_MACHINE, "HARDWARE\\DESCRIPTION\\System\\CentralProcessor\\0", 0, KEY_READ, &hKey) == ERROR_SUCCESS) {
        char brand[256];
        DWORD size = sizeof(brand);
        if (RegQueryValueExA(hKey, "ProcessorNameString", nullptr, nullptr, reinterpret_cast<LPBYTE>(brand), &size) == ERROR_SUCCESS) {
            info.model_name = brand;
        }
        char vendor[256];
        size = sizeof(vendor);
        if (RegQueryValueExA(hKey, "VendorIdentifier", nullptr, nullptr, reinterpret_cast<LPBYTE>(vendor), &size) == ERROR_SUCCESS) {
            info.vendor = vendor;
        }
        RegCloseKey(hKey);
    }

    SYSTEM_INFO sys_info;
    GetNativeSystemInfo(&sys_info);
    info.logical_processors = sys_info.dwNumberOfProcessors;

    switch (sys_info.wProcessorArchitecture) {
        case PROCESSOR_ARCHITECTURE_AMD64:
            info.architecture = "x86_64";
            break;
        case PROCESSOR_ARCHITECTURE_ARM64:
            info.architecture = "arm64";
            break;
        default:
            info.architecture = "Unavailable";
            break;
    }
#endif

    if (info.logical_processors == 0) {
        info.logical_processors = 1;
    }

    return info;
}

} // namespace cpu_benchmark::core::system
