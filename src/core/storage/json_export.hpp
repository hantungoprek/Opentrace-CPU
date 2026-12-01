#pragma once

#include <string>
#include "core/benchmark/benchmark_config.hpp"
#include "core/benchmark/benchmark_result.hpp"
#include "core/system/system_info.hpp"

namespace cpu_benchmark::core::storage {

class JsonExporter {
public:
    static constexpr int SCHEMA_VERSION = 1;

    /// Serialize full benchmark report to UTF-8 JSON string matching Section 12 schema.
    [[nodiscard]] static std::string serialize_report(
        const benchmark::BenchmarkSessionResult& result,
        const system::SystemSummary& sys_info,
        const benchmark::BenchmarkConfig& config,
        const std::string& report_id = ""
    );

    /// Export serialized JSON report to file. Returns false and populates error_out on failure.
    [[nodiscard]] static bool export_to_file(
        const std::string& file_path,
        const benchmark::BenchmarkSessionResult& result,
        const system::SystemSummary& sys_info,
        const benchmark::BenchmarkConfig& config,
        std::string& error_out,
        const std::string& report_id = ""
    );

    /// Escape string for JSON output
    [[nodiscard]] static std::string escape_json(const std::string& input);

    /// Return compiler/build identification string
    [[nodiscard]] static std::string get_compiler_build_info();
};

} // namespace cpu_benchmark::core::storage
