#pragma once

#include <cstdint>
#include <string>

namespace cpu_benchmark::core::monitoring {

struct MonitoringSnapshot {
    bool cpu_usage_available{false};
    double cpu_usage_percent{0.0};
    bool temperature_available{false};
    double temperature_celsius{0.0};
    std::string temperature_source{"Unavailable"};
};

class SystemMonitor {
public:
    SystemMonitor();

    /// Sample current CPU utilization (delta since previous call) and optional temperature.
    /// Low-overhead; missing sensors never fail or block.
    MonitoringSnapshot sample();

    void reset();

private:
    bool has_prev_cpu_times_{false};
    uint64_t prev_total_ticks_{0};
    uint64_t prev_idle_ticks_{0};

    bool read_cpu_ticks(uint64_t& out_total, uint64_t& out_idle) const;
    static void read_cpu_temperature(MonitoringSnapshot& out_snapshot);
};

} // namespace cpu_benchmark::core::monitoring
