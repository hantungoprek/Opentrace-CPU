#pragma once

#include <string>
#include <vector>
#include "core/benchmark/benchmark_config.hpp"
#include "core/benchmark/benchmark_result.hpp"
#include "core/system/system_info.hpp"

namespace cpu_benchmark::core::storage {

struct StoredReport {
    std::string file_path;
    benchmark::BenchmarkSessionResult result;
    system::SystemSummary sys_info;
};

class ResultStorage {
public:
    explicit ResultStorage(std::string history_dir = "");

    [[nodiscard]] static std::string default_history_directory();
    [[nodiscard]] const std::string& history_directory() const noexcept { return history_dir_; }

    /// Save a benchmark session report as a local JSON file and enforce retention limit.
    [[nodiscard]] bool save_report(
        const benchmark::BenchmarkSessionResult& result,
        const system::SystemSummary& sys_info,
        const benchmark::BenchmarkConfig& config,
        int retention_limit,
        std::string& error_out
    );

    /// Load stored history reports sorted newest-first, up to limit.
    [[nodiscard]] std::vector<StoredReport> load_history(int limit = 50) const;

    /// Delete all local history files.
    [[nodiscard]] bool clear_history(std::string& error_out);

    /// Enforce maximum number of stored reports (deletes oldest).
    void enforce_retention(int limit);

    /// Generate default timestamped filename (e.g. cpu_benchmark_20261126_165700.json)
    [[nodiscard]] static std::string make_default_filename(const std::string& extension);

private:
    std::string history_dir_;
};

} // namespace cpu_benchmark::core::storage
