#pragma once

#include <string>
#include "core/benchmark/benchmark_result.hpp"
#include "core/system/system_info.hpp"

namespace cpu_benchmark::core::storage {

class CsvExporter {
public:
    /// Serialize benchmark runs to spreadsheet-friendly UTF-8 CSV format (Section 17).
    [[nodiscard]] static std::string serialize_csv(
        const benchmark::BenchmarkSessionResult& result,
        const system::SystemSummary& sys_info
    );

    /// Export CSV to file. Returns false and populates error_out on failure.
    [[nodiscard]] static bool export_to_file(
        const std::string& file_path,
        const benchmark::BenchmarkSessionResult& result,
        const system::SystemSummary& sys_info,
        std::string& error_out
    );

    [[nodiscard]] static std::string escape_csv(const std::string& field);
};

} // namespace cpu_benchmark::core::storage
