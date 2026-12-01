#include "core/storage/csv_export.hpp"

#include <fstream>
#include <iomanip>
#include <sstream>
#include "core/storage/json_export.hpp"

namespace cpu_benchmark::core::storage {

std::string CsvExporter::escape_csv(const std::string& field) {
    bool needs_quotes = field.find_first_of(",\"\n\r") != std::string::npos;
    if (!needs_quotes) {
        return field;
    }
    std::string out = "\"";
    for (char c : field) {
        if (c == '"') {
            out += "\"\"";
        } else {
            out += c;
        }
    }
    out += "\"";
    return out;
}

std::string CsvExporter::serialize_csv(
    const benchmark::BenchmarkSessionResult& result,
    const system::SystemSummary& sys_info
) {
    std::ostringstream oss;
    oss << "CPU,OS,Timestamp,Workload,Mode,Phase,RunIndex,DurationSeconds,Score,Unit,WorkerCount,Validation,CompilerBuild\n";

    std::string cpu = escape_csv(sys_info.cpu.model_name);
    std::string os = escape_csv(sys_info.os.name + " " + sys_info.os.version);
    std::string ts = escape_csv(result.timestamp);
    std::string mode = escape_csv(result.mode);
    std::string compiler = escape_csv(JsonExporter::get_compiler_build_info());

    auto write_workload = [&](const benchmark::WorkloadResult& wl) {
        if (wl.workload_name.empty()) return;
        std::string wl_name = escape_csv(wl.workload_name);
        std::string unit = escape_csv(wl.unit);

        for (const auto& r : wl.single_core_runs) {
            oss << cpu << "," << os << "," << ts << "," << wl_name << "," << mode << ",Single-Core,"
                << r.run_index << ","
                << std::fixed << std::setprecision(4) << r.elapsed_seconds << ","
                << std::fixed << std::setprecision(4) << r.raw_score << ","
                << unit << ",1,"
                << benchmark::validation_status_to_string(r.validation_status) << ","
                << compiler << "\n";
        }

        for (const auto& r : wl.multi_core_runs) {
            oss << cpu << "," << os << "," << ts << "," << wl_name << "," << mode << ",Multi-Core,"
                << r.run_index << ","
                << std::fixed << std::setprecision(4) << r.elapsed_seconds << ","
                << std::fixed << std::setprecision(4) << r.raw_score << ","
                << unit << "," << wl.multi_core_workers << ","
                << benchmark::validation_status_to_string(r.validation_status) << ","
                << compiler << "\n";
        }
    };

    write_workload(result.sieve_result);
    write_workload(result.matrix_result);
    write_workload(result.sha256_result);

    return oss.str();
}

bool CsvExporter::export_to_file(
    const std::string& file_path,
    const benchmark::BenchmarkSessionResult& result,
    const system::SystemSummary& sys_info,
    std::string& error_out
) {
    if (file_path.empty()) {
        error_out = "Empty file path.";
        return false;
    }

    std::ofstream out(file_path, std::ios::out | std::ios::binary | std::ios::trunc);
    if (!out.is_open()) {
        error_out = "Failed to open CSV file for writing: " + file_path;
        return false;
    }

    std::string csv = serialize_csv(result, sys_info);
    out.write(csv.data(), static_cast<std::streamsize>(csv.size()));
    if (!out.good()) {
        error_out = "Error writing CSV data to file: " + file_path;
        return false;
    }
    out.close();
    return true;
}

} // namespace cpu_benchmark::core::storage
