#include "core/storage/json_export.hpp"

#include <fstream>
#include <iomanip>
#include <sstream>

namespace cpu_benchmark::core::storage {

std::string JsonExporter::escape_json(const std::string& input) {
    std::ostringstream oss;
    for (char c : input) {
        switch (c) {
            case '"':  oss << "\\\""; break;
            case '\\': oss << "\\\\"; break;
            case '\b': oss << "\\b";  break;
            case '\f': oss << "\\f";  break;
            case '\n': oss << "\\n";  break;
            case '\r': oss << "\\r";  break;
            case '\t': oss << "\\t";  break;
            default:
                if (static_cast<unsigned char>(c) < 0x20) {
                    oss << "\\u" << std::hex << std::setw(4) << std::setfill('0')
                        << static_cast<int>(static_cast<unsigned char>(c)) << std::dec;
                } else {
                    oss << c;
                }
                break;
        }
    }
    return oss.str();
}

std::string JsonExporter::get_compiler_build_info() {
    std::ostringstream oss;
#if defined(__clang__)
    oss << "Clang " << __clang_major__ << "." << __clang_minor__ << "." << __clang_patchlevel__;
#elif defined(__GNUC__)
    oss << "GCC " << __GNUC__ << "." << __GNUC_MINOR__ << "." << __GNUC_PATCHLEVEL__;
#elif defined(_MSC_VER)
    oss << "MSVC " << _MSC_VER;
#else
    oss << "Unknown Compiler";
#endif

#if defined(NDEBUG)
    oss << " (Release)";
#else
    oss << " (Debug)";
#endif
    return oss.str();
}

namespace {

void write_runs_array(std::ostringstream& oss, const std::vector<benchmark::RunMetric>& runs, const std::string& indent) {
    oss << "[";
    for (size_t i = 0; i < runs.size(); ++i) {
        if (i > 0) oss << ",";
        oss << "\n" << indent << "  {";
        oss << "\"run_index\": " << runs[i].run_index << ", ";
        oss << "\"elapsed_seconds\": " << std::fixed << std::setprecision(4) << runs[i].elapsed_seconds << ", ";
        oss << "\"raw_score\": " << std::fixed << std::setprecision(4) << runs[i].raw_score << ", ";
        oss << "\"validation\": \"" << benchmark::validation_status_to_string(runs[i].validation_status) << "\"";
        oss << "}";
    }
    if (!runs.empty()) oss << "\n" << indent;
    oss << "]";
}

void write_workload_json(std::ostringstream& oss, const std::string& key, const benchmark::WorkloadResult& wl, bool trailing_comma) {
    oss << "    \"" << key << "\": {\n";
    oss << "      \"workload_name\": \"" << JsonExporter::escape_json(wl.workload_name) << "\",\n";
    oss << "      \"unit\": \"" << JsonExporter::escape_json(wl.unit) << "\",\n";
    oss << "      \"multi_core_workers\": " << wl.multi_core_workers << ",\n";
    oss << "      \"overall_validation\": \"" << benchmark::validation_status_to_string(wl.overall_status) << "\",\n";

    oss << "      \"single_core\": {\n";
    oss << "        \"runs\": ";
    write_runs_array(oss, wl.single_core_runs, "        ");
    oss << ",\n";
    if (wl.single_core_runs.empty()) {
        oss << "        \"median\": null,\n";
        oss << "        \"min\": null,\n";
        oss << "        \"max\": null,\n";
    } else {
        oss << "        \"median\": " << std::fixed << std::setprecision(4) << wl.single_core_median << ",\n";
        oss << "        \"min\": " << std::fixed << std::setprecision(4) << benchmark::WorkloadResult::calculate_min(wl.single_core_runs) << ",\n";
        oss << "        \"max\": " << std::fixed << std::setprecision(4) << benchmark::WorkloadResult::calculate_max(wl.single_core_runs) << ",\n";
    }
    oss << "        \"unit\": \"" << JsonExporter::escape_json(wl.unit) << "\"\n";
    oss << "      },\n";

    oss << "      \"multi_core\": {\n";
    oss << "        \"runs\": ";
    write_runs_array(oss, wl.multi_core_runs, "        ");
    oss << ",\n";
    if (wl.multi_core_runs.empty()) {
        oss << "        \"median\": null,\n";
        oss << "        \"min\": null,\n";
        oss << "        \"max\": null,\n";
    } else {
        oss << "        \"median\": " << std::fixed << std::setprecision(4) << wl.multi_core_median << ",\n";
        oss << "        \"min\": " << std::fixed << std::setprecision(4) << benchmark::WorkloadResult::calculate_min(wl.multi_core_runs) << ",\n";
        oss << "        \"max\": " << std::fixed << std::setprecision(4) << benchmark::WorkloadResult::calculate_max(wl.multi_core_runs) << ",\n";
    }
    oss << "        \"unit\": \"" << JsonExporter::escape_json(wl.unit) << "\"\n";
    oss << "      }\n";

    oss << "    }" << (trailing_comma ? "," : "") << "\n";
}

} // namespace

std::string JsonExporter::serialize_report(
    const benchmark::BenchmarkSessionResult& result,
    const system::SystemSummary& sys_info,
    const benchmark::BenchmarkConfig& config,
    const std::string& report_id
) {
    std::ostringstream oss;
    std::string effective_id = report_id.empty() ? ("report_" + result.timestamp) : report_id;

    oss << "{\n";
    oss << "  \"schema_version\": " << SCHEMA_VERSION << ",\n";
    oss << "  \"report_id\": \"" << escape_json(effective_id) << "\",\n";
    oss << "  \"timestamp\": \"" << escape_json(result.timestamp) << "\",\n";
    oss << "  \"app_version\": \"1.0.0\",\n";
    oss << "  \"profile_version\": \"1.0\",\n";
    oss << "  \"benchmark_mode\": \"" << escape_json(result.mode) << "\",\n";
    oss << "  \"session_status\": \"" << benchmark::validation_status_to_string(result.session_status) << "\",\n";
    oss << "  \"total_elapsed_seconds\": " << std::fixed << std::setprecision(3) << result.total_elapsed_seconds << ",\n";
    oss << "  \"compiler_build\": \"" << escape_json(get_compiler_build_info()) << "\",\n";

    oss << "  \"system\": {\n";
    oss << "    \"cpu_name\": \"" << escape_json(sys_info.cpu.model_name) << "\",\n";
    oss << "    \"cpu_vendor\": \"" << escape_json(sys_info.cpu.vendor) << "\",\n";
    oss << "    \"architecture\": \"" << escape_json(sys_info.cpu.architecture) << "\",\n";
    oss << "    \"logical_processors\": " << sys_info.cpu.logical_processors << ",\n";
    oss << "    \"physical_cores\": \"" << escape_json(sys_info.cpu.physical_cores) << "\",\n";
    oss << "    \"base_frequency\": \"" << escape_json(sys_info.cpu.base_frequency) << "\",\n";
    oss << "    \"total_ram_bytes\": " << sys_info.memory.total_bytes << ",\n";
    oss << "    \"total_ram\": \"" << escape_json(sys_info.memory.total_formatted) << "\",\n";
    oss << "    \"os_name\": \"" << escape_json(sys_info.os.name) << "\",\n";
    oss << "    \"os_version\": \"" << escape_json(sys_info.os.version) << "\",\n";
    oss << "    \"is_virtualized\": " << (sys_info.os.is_virtualized ? "true" : "false") << ",\n";
    oss << "    \"cpu_features\": \"" << escape_json(sys_info.features.to_string()) << "\"\n";
    oss << "  },\n";

    oss << "  \"test_configuration\": {\n";
    oss << "    \"warmup_seconds\": " << config.warmup_seconds.count() << ",\n";
    oss << "    \"single_core_seconds\": " << config.single_core_duration.count() << ",\n";
    oss << "    \"multi_core_seconds\": " << config.multi_core_duration.count() << ",\n";
    oss << "    \"repeat_count\": " << config.repeat_count << ",\n";
    oss << "    \"worker_count\": " << config.worker_count << "\n";
    oss << "  },\n";

    oss << "  \"results\": {\n";
    write_workload_json(oss, "sieve", result.sieve_result, true);
    write_workload_json(oss, "matrix", result.matrix_result, true);
    write_workload_json(oss, "sha256", result.sha256_result, false);
    oss << "  }\n";
    oss << "}\n";

    return oss.str();
}

bool JsonExporter::export_to_file(
    const std::string& file_path,
    const benchmark::BenchmarkSessionResult& result,
    const system::SystemSummary& sys_info,
    const benchmark::BenchmarkConfig& config,
    std::string& error_out,
    const std::string& report_id
) {
    if (file_path.empty()) {
        error_out = "Empty file path.";
        return false;
    }

    std::ofstream out(file_path, std::ios::out | std::ios::binary | std::ios::trunc);
    if (!out.is_open()) {
        error_out = "Failed to open file for writing: " + file_path;
        return false;
    }

    std::string json = serialize_report(result, sys_info, config, report_id);
    out.write(json.data(), static_cast<std::streamsize>(json.size()));
    if (!out.good()) {
        error_out = "Error writing JSON data to file: " + file_path;
        return false;
    }
    out.close();
    return true;
}

} // namespace cpu_benchmark::core::storage
