#include "core/system/os_info.hpp"

#include <array>
#include <fstream>
#include <sstream>

#if defined(__APPLE__)
#include <sys/sysctl.h>
#include <sys/utsname.h>
#elif defined(__linux__)
#include <sys/utsname.h>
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

bool check_apple_virtualization() {
    int vmm_present = 0;
    size_t size = sizeof(vmm_present);
    if (sysctlbyname("kern.hv_vmm_present", &vmm_present, &size, nullptr, 0) == 0 && vmm_present != 0) {
        return true;
    }
    std::string brand = get_sysctl_string("machdep.cpu.brand_string");
    if (brand.find("Virtual") != std::string::npos ||
        brand.find("QEMU") != std::string::npos ||
        brand.find("VMware") != std::string::npos ||
        brand.find("VirtualBox") != std::string::npos) {
        return true;
    }
    return false;
}
#elif defined(__linux__)
std::string parse_os_release_field(const std::string& field_name) {
    std::ifstream file("/etc/os-release");
    if (!file.is_open()) {
        return "Unavailable";
    }
    std::string line;
    while (std::getline(file, line)) {
        if (line.rfind(field_name + "=", 0) == 0) {
            std::string val = line.substr(field_name.length() + 1);
            if (!val.empty() && (val.front() == '"' || val.front() == '\'')) {
                val.erase(0, 1);
            }
            if (!val.empty() && (val.back() == '"' || val.back() == '\'')) {
                val.pop_back();
            }
            return val.empty() ? "Unavailable" : val;
        }
    }
    return "Unavailable";
}

bool check_linux_virtualization() {
    std::ifstream dmi("/sys/class/dmi/id/product_name");
    if (dmi.is_open()) {
        std::string prod;
        std::getline(dmi, prod);
        if (prod.find("KVM") != std::string::npos ||
            prod.find("VirtualBox") != std::string::npos ||
            prod.find("VMware") != std::string::npos ||
            prod.find("QEMU") != std::string::npos) {
            return true;
        }
    }
    return false;
}
#endif

} // namespace

OSInfo OSInfoProvider::get_os_info() {
    OSInfo info;

#if defined(__APPLE__)
    info.name = "macOS";
    info.version = get_sysctl_string("kern.osproductversion");
    info.build = get_sysctl_string("kern.osversion");

    struct utsname uts{};
    if (uname(&uts) == 0) {
        info.architecture = uts.machine;
    } else {
        info.architecture = "Unavailable";
    }

    info.is_virtualized = check_apple_virtualization();

#elif defined(__linux__)
    std::string dist_name = parse_os_release_field("NAME");
    info.name = (dist_name != "Unavailable") ? dist_name : "Linux";
    info.version = parse_os_release_field("VERSION_ID");
    if (info.version == "Unavailable") {
        info.version = parse_os_release_field("VERSION");
    }

    struct utsname uts{};
    if (uname(&uts) == 0) {
        info.build = uts.release;
        info.architecture = uts.machine;
    }

    info.is_virtualized = check_linux_virtualization();

#elif defined(_WIN32)
    info.name = "Windows";
    SYSTEM_INFO sys_info;
    GetNativeSystemInfo(&sys_info);

    switch (sys_info.wProcessorArchitecture) {
        case PROCESSOR_ARCHITECTURE_AMD64:
            info.architecture = "x86_64";
            break;
        case PROCESSOR_ARCHITECTURE_ARM64:
            info.architecture = "arm64";
            break;
        case PROCESSOR_ARCHITECTURE_INTEL:
            info.architecture = "x86";
            break;
        default:
            info.architecture = "Unavailable";
            break;
    }

    OSVERSIONINFOEX osvi{};
    osvi.dwOSVersionInfoSize = sizeof(OSVERSIONINFOEX);
    info.version = "10+";
    info.build = "Unavailable";
    info.is_virtualized = false;
#else
    info.name = "Unknown OS";
#endif

    return info;
}

} // namespace cpu_benchmark::core::system
