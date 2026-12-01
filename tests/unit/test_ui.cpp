#include <QApplication>
#include <cassert>
#include <iostream>
#include "core/benchmark/benchmark_result.hpp"
#include "core/system/system_info.hpp"
#include "ui/common/theme_manager.hpp"
#include "ui/main_window.hpp"

using namespace cpu_benchmark::ui;
namespace core = cpu_benchmark::core;

int main(int argc, char* argv[]) {
    qputenv("QT_QPA_PLATFORM", "offscreen");
    QApplication app(argc, argv);

    std::cout << "=== Unit Tests: Desktop UI (Phase 4) ===" << std::endl;

    // Test 1: ThemeManager Dark / Light / System
    common::ThemeManager::apply_theme(app, common::AppTheme::Dark);
    common::ThemeManager::apply_theme(app, common::AppTheme::Light);
    common::ThemeManager::apply_theme(app, common::AppTheme::System);
    common::ThemeManager::apply_theme(app, common::AppTheme::Dark);
    std::cout << "  Passed: ThemeManager Dark/Light/System applied without errors." << std::endl;

    // Test 2: MainWindow construction and minimum size
    MainWindow window;
    assert(window.minimumWidth() >= 1280);
    assert(window.minimumHeight() >= 720);
    std::cout << "  Passed: MainWindow initialized (min 1280x720)." << std::endl;

    // Test 3: Results & History widgets with synthetic session result
    auto sys = core::system::SystemInfo::get_summary();
    core::benchmark::BenchmarkSessionResult res;
    res.mode = "quick";
    res.timestamp = "2026-11-26T09:00:00Z";
    res.total_elapsed_seconds = 62.5;
    res.session_status = core::benchmark::ValidationStatus::Passed;
    res.sieve_result.workload_name = "Sieve of Eratosthenes";
    res.sieve_result.unit = "iterations/s";
    res.sieve_result.multi_core_workers = sys.cpu.logical_processors;
    res.sieve_result.single_core_median = 1.25;
    res.sieve_result.multi_core_median = 4.50;
    res.sieve_result.overall_status = core::benchmark::ValidationStatus::Passed;
    res.sieve_result.single_core_runs.push_back({1, 10.0, 1.25, "iterations/s", core::benchmark::ValidationStatus::Passed, ""});
    res.sieve_result.multi_core_runs.push_back({1, 10.0, 4.50, "iterations/s", core::benchmark::ValidationStatus::Passed, ""});

    results::ResultsWidget results_widget;
    results_widget.display_result(res, sys);

    history::HistoryWidget history_widget;
    history_widget.add_entry(res, sys);
    std::cout << "  Passed: ResultsWidget and HistoryWidget populated cleanly." << std::endl;

    std::cout << "All Desktop UI tests PASSED." << std::endl;
    return 0;
}
