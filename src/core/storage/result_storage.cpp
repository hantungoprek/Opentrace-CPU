#include "core/storage/result_storage.hpp"

#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <regex>
#include <sstream>
#include "core/storage/json_export.hpp"

namespace fs = std::filesystem;

namespace cpu_benchmark::core::storage {

namespace {

benchmark::ValidationStatus parse_status(const std::string& s) {
    if (s == "passed") return benchmark::ValidationStatus::Passed;
    if (s == "failed") return benchmark::ValidationStatus::Failed;
    if (s == "cancelled") return benchmark::ValidationStatus::Cancelled;
    return benchmark::ValidationStatus::Incomplete;
}

std::string extract_json_string(const std::string& src, const std::string& key, size_t start_pos = 0, size_t end_pos = std::string::npos) {
    std::string pattern = "\"" + key + "\": \"";
    size_t pos = src.find(pattern, start_pos);
    if (pos == std::string::npos || pos >= end_pos) return "";
    pos += pattern.size();
    std::string out;
    bool escaped = false;
    for (size_t i = pos; i < src.size() && i < end_pos; ++i) {
        char c = src[i];
        if (escaped) {
            out += c;
            escaped = false;
        } else if (c == '\\') {
            escaped = true;
        } else if (c == '"') {
            break;
        } else {
            out += c;
        }
    }
    return out;
}

double extract_json_double(const std::string& src, const std::string& key, size_t start_pos = 0, size_t end_pos = std::string::npos) {
    std::string pattern = "\"" + key + "\": ";
    size_t pos = src.find(pattern, start_pos);
    if (pos == std::string::npos || pos >= end_pos) return 0.0;
    pos += pattern.size();
    if (src.compare(pos, 4, "null") == 0) return 0.0;
    try {
        return std::stod(src.substr(pos));
    } catch (...) {
        return 0.0;
    }
}

uint32_t extract_json_uint(const std::string& src, const std::string& key, size_t start_pos = 0, size_t end_pos = std::string::npos) {
    std::string pattern = "\"" + key + "\": ";
    size_t pos = src.find(pattern, start_pos);
    if (pos == std::string::npos || pos >= end_pos) return 0;
    pos += pattern.size();
    try {
        return static_cast<uint32_t>(std::stoul(src.substr(pos)));
    } catch (...) {
        return 0;
    }
}

std::vector<benchmark::RunMetric> extract_runs(const std::string& src, size_t section_start, size_t section_end, const std::string& unit) {
    std::vector<benchmark::RunMetric> runs;
    size_t runs_pos = src.find("\"runs\": [", section_start);
    if (runs_pos == std::string::npos || runs_pos >= section_end) return runs;
    size_t arr_end = src.find("]", runs_pos);
    if (arr_end == std::string::npos || arr_end > section_end) return runs;

    size_t cursor = runs_pos;
    while (cursor < arr_end) {
        size_t obj_start = src.find("{", cursor);
        if (obj_start == std::string::npos || obj_start >= arr_end) break;
        size_t obj_end = src.find("}", obj_start);
        if (obj_end == std::string::npos || obj_end > arr_end) break;

        benchmark::RunMetric m;
        m.run_index = extract_json_uint(src, "run_index", obj_start, obj_end);
        m.elapsed_seconds = extract_json_double(src, "elapsed_seconds", obj_start, obj_end);
        m.raw_score = extract_json_double(src, "raw_score", obj_start, obj_end);
        m.unit = unit;
        m.validation_status = parse_status(extract_json_string(src, "validation", obj_start, obj_end));
        runs.push_back(m);

        cursor = obj_end + 1;
    }
    return runs;
}

void parse_workload_section(const std::string& src, const std::string& key, benchmark::WorkloadResult& out) {
    std::string marker = "\"" + key + "\": {";
    size_t wl_start = src.find(marker);
    if (wl_start == std::string::npos) return;

    size_t next_wl = std::string::npos;
    if (key == "sieve") next_wl = src.find("\"matrix\": {", wl_start);
    else if (key == "matrix") next_wl = src.find("\"sha256\": {", wl_start);
    size_t wl_end = (next_wl != std::string::npos) ? next_wl : src.size();

    out.workload_name = extract_json_string(src, "workload_name", wl_start, wl_end);
    out.unit = extract_json_string(src, "unit", wl_start, wl_end);
    out.multi_core_workers = extract_json_uint(src, "multi_core_workers", wl_start, wl_end);
    out.overall_status = parse_status(extract_json_string(src, "overall_validation", wl_start, wl_end));

    size_t sc_pos = src.find("\"single_core\": {", wl_start);
    size_t mc_pos = src.find("\"multi_core\": {", wl_start);
    if (sc_pos != std::string::npos && sc_pos < wl_end) {
        size_t sc_end = (mc_pos != std::string::npos && mc_pos < wl_end) ? mc_pos : wl_end;
        out.single_core_runs = extract_runs(src, sc_pos, sc_end, out.unit);
        out.single_core_median = extract_json_double(src, "median", sc_pos, sc_end);
    }
    if (mc_pos != std::string::npos && mc_pos < wl_end) {
        out.multi_core_runs = extract_runs(src, mc_pos, wl_end, out.unit);
        out.multi_core_median = extract_json_double(src, "median", mc_pos, wl_end);
    }
}

} // namespace

ResultStorage::ResultStorage(std::string history_dir)
    : history_dir_(history_dir.empty() ? default_history_directory() : std::move(history_dir)) {}

std::string ResultStorage::default_history_directory() {
#if defined(_WIN32)
    const char* appdata = std::getenv("APPDATA");
    fs::path base = appdata ? fs::path(appdata) : fs::temp_directory_path();
    return (base / "CPUBenchmark" / "history").string();
#elif defined(__APPLE__)
    const char* home = std::getenv("HOME");
    fs::path base = home ? fs::path(home) : fs::temp_directory_path();
    return (base / "Library" / "Application Support" / "CPUBenchmark" / "history").string();
#else
    const char* xdg = std::getenv("XDG_DATA_HOME");
    const char* home = std::getenv("HOME");
    fs::path base = xdg ? fs::path(xdg) : (home ? (fs::path(home) / ".local" / "share") : fs::temp_directory_path());
    return (base / "cpu-benchmark" / "history").string();
#endif
}

std::string ResultStorage::make_default_filename(const std::string& extension) {
    auto now = std::chrono::system_clock::now();
    std::time_t t = std::chrono::system_clock::to_time_t(now);
    std::tm tm_buf{};
#if defined(_WIN32)
    localtime_s(&tm_buf, &t);
#else
    localtime_r(&t, &tm_buf);
#endif
    std::ostringstream oss;
    oss << "cpu_benchmark_" << std::put_time(&tm_buf, "%Y%m%d_%H%M%S") << "." << extension;
    return oss.str();
}

bool ResultStorage::save_report(
    const benchmark::BenchmarkSessionResult& result,
    const system::SystemSummary& sys_info,
    const benchmark::BenchmarkConfig& config,
    int retention_limit,
    std::string& error_out
) {
    std::error_code ec;
    fs::create_directories(history_dir_, ec);
    if (ec) {
        error_out = "Failed to create history directory: " + ec.message();
        return false;
    }

    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();
    std::string filename = "report_" + std::to_string(ms) + ".json";
    fs::path full_path = fs::path(history_dir_) / filename;

    if (!JsonExporter::export_to_file(full_path.string(), result, sys_info, config, error_out)) {
        return false;
    }

    if (retention_limit > 0) {
        enforce_retention(retention_limit);
    }
    return true;
}

std::vector<StoredReport> ResultStorage::load_history(int limit) const {
    std::vector<StoredReport> reports;
    std::error_code ec;
    if (!fs::exists(history_dir_, ec) || !fs::is_directory(history_dir_, ec)) {
        return reports;
    }

    std::vector<fs::directory_entry> files;
    for (const auto& entry : fs::directory_iterator(history_dir_, ec)) {
        if (ec) break;
        if (entry.is_regular_file() && entry.path().extension() == ".json") {
            files.push_back(entry);
        }
    }

    // Sort newest first by filename / last write time
    std::sort(files.begin(), files.end(), [](const fs::directory_entry& a, const fs::directory_entry& b) {
        return a.path().filename().string() > b.path().filename().string();
    });

    for (const auto& file : files) {
        if (limit > 0 && static_cast<int>(reports.size()) >= limit) {
            break;
        }
        std::ifstream in(file.path());
        if (!in.is_open()) continue;
        std::ostringstream ss;
        ss << in.rdbuf();
        std::string content = ss.str();

        StoredReport report;
        report.file_path = file.path().string();
        report.result.timestamp = extract_json_string(content, "timestamp");
        report.result.mode = extract_json_string(content, "benchmark_mode");
        report.result.session_status = parse_status(extract_json_string(content, "session_status"));
        report.result.total_elapsed_seconds = extract_json_double(content, "total_elapsed_seconds");

        report.sys_info.cpu.model_name = extract_json_string(content, "cpu_name");
        report.sys_info.cpu.vendor = extract_json_string(content, "cpu_vendor");
        report.sys_info.cpu.architecture = extract_json_string(content, "architecture");
        report.sys_info.cpu.logical_processors = extract_json_uint(content, "logical_processors");
        report.sys_info.os.name = extract_json_string(content, "os_name");
        report.sys_info.os.version = extract_json_string(content, "os_version");

        parse_workload_section(content, "sieve", report.result.sieve_result);
        parse_workload_section(content, "matrix", report.result.matrix_result);
        parse_workload_section(content, "sha256", report.result.sha256_result);

        if (!report.result.timestamp.empty()) {
            reports.push_back(std::move(report));
        }
    }

    return reports;
}

bool ResultStorage::clear_history(std::string& error_out) {
    std::error_code ec;
    if (!fs::exists(history_dir_, ec)) {
        return true;
    }

    for (const auto& entry : fs::directory_iterator(history_dir_, ec)) {
        if (ec) {
            error_out = "Error scanning history directory: " + ec.message();
            return false;
        }
        if (entry.is_regular_file() && entry.path().extension() == ".json") {
            fs::remove(entry.path(), ec);
            if (ec) {
                error_out = "Failed to delete history file: " + ec.message();
                return false;
            }
        }
    }
    return true;
}

void ResultStorage::enforce_retention(int limit) {
    if (limit <= 0) return;
    std::error_code ec;
    if (!fs::exists(history_dir_, ec)) return;

    std::vector<fs::path> files;
    for (const auto& entry : fs::directory_iterator(history_dir_, ec)) {
        if (ec) break;
        if (entry.is_regular_file() && entry.path().extension() == ".json") {
            files.push_back(entry.path());
        }
    }

    if (static_cast<int>(files.size()) <= limit) return;

    std::sort(files.begin(), files.end(), [](const fs::path& a, const fs::path& b) {
        return a.filename().string() > b.filename().string();
    });

    for (size_t i = static_cast<size_t>(limit); i < files.size(); ++i) {
        fs::remove(files[i], ec);
    }
}

} // namespace cpu_benchmark::core::storage
