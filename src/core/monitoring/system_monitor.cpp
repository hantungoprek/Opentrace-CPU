#include "core/monitoring/system_monitor.hpp"

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <sstream>

#if defined(__APPLE__)
#include <mach/mach.h>
#include <mach/mach_host.h>
#elif defined(_WIN32)
#include <windows.h>
#endif

namespace cpu_benchmark::core::monitoring {

SystemMonitor::SystemMonitor() {
    uint64_t total = 0;
    uint64_t idle = 0;
    if (read_cpu_ticks(total, idle)) {
        prev_total_ticks_ = total;
        prev_idle_ticks_ = idle;
        has_prev_cpu_times_ = true;
    }
}

void SystemMonitor::reset() {
    has_prev_cpu_times_ = false;
    prev_total_ticks_ = 0;
    prev_idle_ticks_ = 0;
}

bool SystemMonitor::read_cpu_ticks(uint64_t& out_total, uint64_t& out_idle) const {
#if defined(__APPLE__)
    host_cpu_load_info_data_t cpu_info{};
    mach_msg_type_number_t count = HOST_CPU_LOAD_INFO_COUNT;
    if (host_statistics(mach_host_self(), HOST_CPU_LOAD_INFO,
                        reinterpret_cast<host_info_t>(&cpu_info), &count) == KERN_SUCCESS) {
        uint64_t user = cpu_info.cpu_ticks[CPU_STATE_USER];
        uint64_t sys = cpu_info.cpu_ticks[CPU_STATE_SYSTEM];
        uint64_t nice = cpu_info.cpu_ticks[CPU_STATE_NICE];
        uint64_t idle = cpu_info.cpu_ticks[CPU_STATE_IDLE];
        out_total = user + sys + nice + idle;
        out_idle = idle;
        return true;
    }
    return false;
#elif defined(__linux__)
    std::ifstream stat_file("/proc/stat");
    if (!stat_file.is_open()) {
        return false;
    }
    std::string line;
    if (std::getline(stat_file, line)) {
        std::istringstream iss(line);
        std::string label;
        uint64_t user = 0, nice = 0, sys = 0, idle = 0, iowait = 0, irq = 0, softirq = 0, steal = 0;
        iss >> label >> user >> nice >> sys >> idle >> iowait >> irq >> softirq >> steal;
        if (label == "cpu") {
            out_idle = idle + iowait;
            out_total = user + nice + sys + out_idle + irq + softirq + steal;
            return true;
        }
    }
    return false;
#elif defined(_WIN32)
    FILETIME idle_time{}, kernel_time{}, user_time{};
    if (GetSystemTimes(&idle_time, &kernel_time, &user_time)) {
        auto to_u64 = [](const FILETIME& ft) -> uint64_t {
            return (static_cast<uint64_t>(ft.dwHighDateTime) << 32) | ft.dwLowDateTime;
        };
        uint64_t idle = to_u64(idle_time);
        uint64_t kernel = to_u64(kernel_time);
        uint64_t user = to_u64(user_time);
        out_total = kernel + user;
        out_idle = idle;
        return true;
    }
    return false;
#else
    (void)out_total;
    (void)out_idle;
    return false;
#endif
}

void SystemMonitor::read_cpu_temperature(MonitoringSnapshot& out_snapshot) {
    out_snapshot.temperature_available = false;
    out_snapshot.temperature_celsius = 0.0;
    out_snapshot.temperature_source = "Unavailable";

#if defined(__linux__)
    namespace fs = std::filesystem;
    std::error_code ec;
    const fs::path hwmon_root("/sys/class/hwmon");
    if (fs::exists(hwmon_root, ec) && fs::is_directory(hwmon_root, ec)) {
        for (const auto& entry : fs::directory_iterator(hwmon_root, ec)) {
            if (ec) break;
            fs::path name_path = entry.path() / "name";
            std::ifstream name_file(name_path);
            if (!name_file.is_open()) continue;

            std::string sensor_name;
            std::getline(name_file, sensor_name);
            // Only accept known CPU thermal drivers; never mislabel motherboard/ambient sensors
            if (sensor_name == "coretemp" || sensor_name == "k10temp" ||
                sensor_name == "zenpower" || sensor_name == "cpu_thermal") {
                fs::path temp_path = entry.path() / "temp1_input";
                std::ifstream temp_file(temp_path);
                if (temp_file.is_open()) {
                    long millidegrees = 0;
                    if (temp_file >> millidegrees && millidegrees > 0 && millidegrees < 150000) {
                        out_snapshot.temperature_available = true;
                        out_snapshot.temperature_celsius = static_cast<double>(millidegrees) / 1000.0;
                        out_snapshot.temperature_source = "hwmon/" + sensor_name;
                        return;
                    }
                }
            }
        }
    }
#else
    // macOS and Windows do not expose unprivileged CPU die temperature via standard OS APIs.
    // Report Unavailable rather than fabricating or using unrelated sensors.
#endif
}

MonitoringSnapshot SystemMonitor::sample() {
    MonitoringSnapshot snap;

    uint64_t total = 0;
    uint64_t idle = 0;
    if (read_cpu_ticks(total, idle)) {
        if (has_prev_cpu_times_ && total > prev_total_ticks_) {
            uint64_t total_delta = total - prev_total_ticks_;
            uint64_t idle_delta = (idle >= prev_idle_ticks_) ? (idle - prev_idle_ticks_) : 0;
            uint64_t busy_delta = (total_delta >= idle_delta) ? (total_delta - idle_delta) : 0;
            double pct = (static_cast<double>(busy_delta) / static_cast<double>(total_delta)) * 100.0;
            snap.cpu_usage_available = true;
            snap.cpu_usage_percent = std::clamp(pct, 0.0, 100.0);
        }
        prev_total_ticks_ = total;
        prev_idle_ticks_ = idle;
        has_prev_cpu_times_ = true;
    }

    read_cpu_temperature(snap);
    return snap;
}

} // namespace cpu_benchmark::core::monitoring
