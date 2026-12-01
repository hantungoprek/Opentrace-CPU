#pragma once

#include <QButtonGroup>
#include <QMainWindow>
#include <QPushButton>
#include <QStackedWidget>
#include <vector>
#include "core/system/system_info.hpp"
#include "ui/about/about_widget.hpp"
#include "ui/benchmark/benchmark_widget.hpp"
#include "ui/common/benchmark_worker.hpp"
#include "ui/dashboard/dashboard_widget.hpp"
#include "ui/history/history_widget.hpp"
#include "ui/results/results_widget.hpp"
#include "ui/settings/settings_widget.hpp"

namespace cpu_benchmark::ui {

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow() override = default;

private slots:
    void navigate_to(int index);
    void on_benchmark_finished(const cpu_benchmark::core::benchmark::BenchmarkSessionResult& result);

private:
    core::system::SystemSummary sys_summary_{};
    core::benchmark::BenchmarkConfig last_config_{};
    common::BenchmarkWorker* worker_{nullptr};

    QButtonGroup* nav_group_{nullptr};
    std::vector<QPushButton*> nav_buttons_;
    QStackedWidget* stack_{nullptr};

    dashboard::DashboardWidget* dashboard_view_{nullptr};
    benchmark::BenchmarkWidget* benchmark_view_{nullptr};
    results::ResultsWidget* results_view_{nullptr};
    history::HistoryWidget* history_view_{nullptr};
    settings::SettingsWidget* settings_view_{nullptr};
    about::AboutWidget* about_view_{nullptr};
};

} // namespace cpu_benchmark::ui
