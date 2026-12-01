#include <cassert>
#include <chrono>
#include <filesystem>
#include <iostream>
#include <thread>
#include "core/benchmark/benchmark_config.hpp"
#include "core/benchmark/benchmark_result.hpp"
#include "core/monitoring/system_monitor.hpp"
#include "core/storage/csv_export.hpp"
#include "core/storage/json_export.hpp"
#include "core/storage/result_storage.hpp"
#include "core/system/system_info.hpp"

namespace fs = std::filesystem;
using namespace cpu_benchmark::core;

namespace {

benchmark::BenchmarkSessionResult make_sample_result() {
    benchmark::BenchmarkSessionResult res;
    res.mode = "standard";
    res.timestamp = "2026-11-26T10:00:00Z";
    res.total_elapsed_seconds = 512.4;
    res.session_status = benchmark::ValidationStatus::Passed;

    res.sieve_result.workload_name = "Sieve of Eratosthenes";
    res.sieve_result.unit = "iterations/s";
    res.sieve_result.multi_core_workers = 8;
    res.sieve_result.single_core_median = 1.50;
    res.sieve_result.multi_core_median = 6.20;
    res.sieve_result.overall_status = benchmark::ValidationStatus::Passed;
    res.sieve_result.single_core_runs.push_back({1, 15.0, 1.50, "iterations/s", benchmark::ValidationStatus::Passed, ""});
    res.sieve_result.multi_core_runs.push_back({1, 30.0, 6.20, "iterations/s", benchmark::ValidationStatus::Passed, ""});

    res.matrix_result.workload_name = "Matrix Multiplication";
    res.matrix_result.unit = "GFLOPS";
    res.matrix_result.multi_core_workers = 8;
    res.matrix_result.single_core_median = 12.34;
    res.matrix_result.multi_core_median = 54.32;
    res.matrix_result.overall_status = benchmark::ValidationStatus::Passed;
    res.matrix_result.single_core_runs.push_back({1, 15.0, 12.34, "GFLOPS", benchmark::ValidationStatus::Passed, ""});
    res.matrix_result.multi_core_runs.push_back({1, 30.0, 54.32, "GFLOPS", benchmark::ValidationStatus::Passed, ""});

    res.sha256_result.workload_name = "SHA-256";
    res.sha256_result.unit = "MB/s";
    res.sha256_result.multi_core_workers = 8;
    res.sha256_result.single_core_median = 310.0;
    res.sha256_result.multi_core_median = 1240.0;
    res.sha256_result.overall_status = benchmark::ValidationStatus::Passed;
    res.sha256_result.single_core_runs.push_back({1, 15.0, 310.0, "MB/s", benchmark::ValidationStatus::Passed, ""});
    res.sha256_result.multi_core_runs.push_back({1, 30.0, 1240.0, "MB/s", benchmark::ValidationStatus::Passed, ""});

    return res;
}

} // namespace

void test_system_monitor() {
    std::cout << "[Test] Running test_system_monitor..." << std::endl;
    monitoring::SystemMonitor monitor;
    std::this_thread::sleep_for(std::chrono::milliseconds(150));
    auto snap = monitor.sample();

    if (snap.cpu_usage_available) {
        assert(snap.cpu_usage_percent >= 0.0 && snap.cpu_usage_percent <= 100.0);
        std::cout << "  Passed: CPU usage sampled = " << snap.cpu_usage_percent << "%" << std::endl;
    } else {
        std::cout << "  Passed: CPU usage gracefully reported Unavailable." << std::endl;
    }

    assert(!snap.temperature_source.empty());
    std::cout << "  Passed: Temperature source = " << snap.temperature_source << std::endl;
}

void test_json_and_csv_export(const fs::path& temp_dir) {
    std::cout << "[Test] Running test_json_and_csv_export..." << std::endl;
    auto sys = system::SystemInfo::get_summary();
    auto cfg = benchmark::BenchmarkConfig::create_standard();
    auto res = make_sample_result();

    std::string json_str = storage::JsonExporter::serialize_report(res, sys, cfg);
    assert(json_str.find("\"schema_version\": 1") != std::string::npos);
    assert(json_str.find("\"sieve\"") != std::string::npos);
    assert(json_str.find("\"matrix\"") != std::string::npos);
    assert(json_str.find("\"sha256\"") != std::string::npos);

    std::string err;
    fs::path json_path = temp_dir / "test_report.json";
    assert(storage::JsonExporter::export_to_file(json_path.string(), res, sys, cfg, err));
    assert(fs::exists(json_path));

    // Invalid path handling
    assert(!storage::JsonExporter::export_to_file("", res, sys, cfg, err));
    assert(!err.empty());

    std::string csv_str = storage::CsvExporter::serialize_csv(res, sys);
    assert(csv_str.find("CPU,OS,Timestamp,Workload,Mode") != std::string::npos);
    assert(csv_str.find("Sieve of Eratosthenes") != std::string::npos);
    assert(csv_str.find("Matrix Multiplication") != std::string::npos);
    assert(csv_str.find("SHA-256") != std::string::npos);

    fs::path csv_path = temp_dir / "test_report.csv";
    assert(storage::CsvExporter::export_to_file(csv_path.string(), res, sys, err));
    assert(fs::exists(csv_path));

    std::cout << "  Passed: JSON and CSV export verified." << std::endl;
}

void test_result_storage_history(const fs::path& temp_dir) {
    std::cout << "[Test] Running test_result_storage_history..." << std::endl;
    fs::path hist_dir = temp_dir / "history";
    storage::ResultStorage store(hist_dir.string());

    auto sys = system::SystemInfo::get_summary();
    auto cfg = benchmark::BenchmarkConfig::create_standard();
    auto res = make_sample_result();

    std::string err;
    assert(store.save_report(res, sys, cfg, 2, err));
    std::this_thread::sleep_for(std::chrono::milliseconds(10));
    assert(store.save_report(res, sys, cfg, 2, err));
    std::this_thread::sleep_for(std::chrono::milliseconds(10));
    assert(store.save_report(res, sys, cfg, 2, err));

    // Retention limit = 2 must keep at most 2 reports
    auto loaded = store.load_history(10);
    assert(loaded.size() == 2);
    assert(loaded[0].result.sieve_result.single_core_median == 1.50);
    assert(loaded[0].result.matrix_result.multi_core_median == 54.32);
    assert(loaded[0].result.sha256_result.multi_core_median == 1240.0);

    assert(store.clear_history(err));
    assert(store.load_history(10).empty());

    std::cout << "  Passed: ResultStorage save, load, retention, and clear verified." << std::endl;
}

int main() {
    std::cout << "=== Unit Tests: Monitoring & Storage (Phase 5) ===" << std::endl;
    fs::path temp_dir = fs::temp_directory_path() / "cpu_benchmark_phase5_test";
    std::error_code ec;
    fs::remove_all(temp_dir, ec);
    fs::create_directories(temp_dir, ec);

    test_system_monitor();
    test_json_and_csv_export(temp_dir);
    test_result_storage_history(temp_dir);

    fs::remove_all(temp_dir, ec);
    std::cout << "All Monitoring & Storage tests PASSED." << std::endl;
    return 0;
}
