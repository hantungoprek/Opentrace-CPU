#include "ui/main_window.hpp"

#include <QApplication>
#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QShortcut>
#include <QVBoxLayout>
#include "ui/common/theme_manager.hpp"

namespace cpu_benchmark::ui {

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent) {
    setWindowTitle("CPU Benchmark v1.0.0");
    setMinimumSize(1280, 720);

    sys_summary_ = core::system::SystemInfo::get_summary();
    worker_ = new common::BenchmarkWorker(this);

    auto* central = new QWidget(this);
    auto* root_layout = new QHBoxLayout(central);
    root_layout->setContentsMargins(0, 0, 0, 0);
    root_layout->setSpacing(0);
    setCentralWidget(central);

    // Sidebar
    auto* sidebar = new QFrame();
    sidebar->setObjectName("Sidebar");
    sidebar->setFixedWidth(220);
    auto* side_layout = new QVBoxLayout(sidebar);
    side_layout->setContentsMargins(14, 20, 14, 20);
    side_layout->setSpacing(6);

    auto* brand = new QLabel("CPU BENCHMARK");
    brand->setObjectName("SectionTitle");
    brand->setContentsMargins(8, 0, 0, 14);
    side_layout->addWidget(brand);

    nav_group_ = new QButtonGroup(this);
    nav_group_->setExclusive(true);

    const QStringList nav_labels = {
        "Dashboard",
        "Benchmark",
        "Results",
        "History",
        "Settings",
        "About"
    };

    for (int i = 0; i < nav_labels.size(); ++i) {
        auto* btn = new QPushButton(nav_labels[i]);
        btn->setObjectName("NavButton");
        btn->setCheckable(true);
        btn->setCursor(Qt::PointingHandCursor);
        if (i == 0) btn->setChecked(true);
        nav_group_->addButton(btn, i);
        nav_buttons_.push_back(btn);
        side_layout->addWidget(btn);

        // Keyboard accessibility: Ctrl+1..6
        auto* shortcut = new QShortcut(QKeySequence(QString("Ctrl+%1").arg(i + 1)), this);
        connect(shortcut, &QShortcut::activated, this, [this, i]() {
            navigate_to(i);
        });
    }

    side_layout->addStretch();
    auto* footer_lbl = new QLabel("Offline • CPU-Only • v1.0");
    footer_lbl->setObjectName("MutedText");
    footer_lbl->setContentsMargins(8, 0, 0, 0);
    side_layout->addWidget(footer_lbl);

    root_layout->addWidget(sidebar);

    // Main Stacked Content
    stack_ = new QStackedWidget();
    dashboard_view_ = new dashboard::DashboardWidget();
    dashboard_view_->set_system_summary(sys_summary_);

    benchmark_view_ = new benchmark::BenchmarkWidget(sys_summary_.cpu.logical_processors);
    results_view_ = new results::ResultsWidget();
    history_view_ = new history::HistoryWidget();
    settings_view_ = new settings::SettingsWidget(sys_summary_.cpu.logical_processors);
    about_view_ = new about::AboutWidget();

    stack_->addWidget(dashboard_view_); // 0
    stack_->addWidget(benchmark_view_); // 1
    stack_->addWidget(results_view_);   // 2
    stack_->addWidget(history_view_);   // 3
    stack_->addWidget(settings_view_);  // 4
    stack_->addWidget(about_view_);     // 5

    root_layout->addWidget(stack_, 1);

    // Navigation wiring
    connect(nav_group_, &QButtonGroup::idClicked, this, &MainWindow::navigate_to);

    // Dashboard -> Benchmark quick launch
    connect(dashboard_view_, &dashboard::DashboardWidget::launch_benchmark_requested, this,
            [this](core::benchmark::BenchmarkMode mode) {
                benchmark_view_->set_mode(mode);
                navigate_to(1);
            });

    // BenchmarkWorker wiring
    connect(benchmark_view_, &benchmark::BenchmarkWidget::start_requested, this,
            [this](const core::benchmark::BenchmarkConfig& cfg) {
                last_config_ = cfg;
                worker_->start_benchmark(cfg);
            });
    connect(benchmark_view_, &benchmark::BenchmarkWidget::cancel_requested,
            worker_, &common::BenchmarkWorker::request_cancel);

    connect(worker_, &common::BenchmarkWorker::progress_updated,
            benchmark_view_, &benchmark::BenchmarkWidget::on_progress_updated,
            Qt::QueuedConnection);
    connect(worker_, &common::BenchmarkWorker::benchmark_finished,
            this, &MainWindow::on_benchmark_finished,
            Qt::QueuedConnection);

    // History -> Results inspection
    connect(history_view_, &history::HistoryWidget::view_result_requested, this,
            [this](const core::benchmark::BenchmarkSessionResult& res, const core::system::SystemSummary& sys) {
                results_view_->display_result(res, sys);
                navigate_to(2);
            });

    // Settings wiring
    connect(settings_view_, &settings::SettingsWidget::theme_changed, this,
            [](common::AppTheme theme) {
                if (auto* app = qobject_cast<QApplication*>(QApplication::instance())) {
                    common::ThemeManager::apply_theme(*app, theme);
                }
            });
    connect(settings_view_, &settings::SettingsWidget::default_worker_count_changed,
            benchmark_view_, &benchmark::BenchmarkWidget::set_default_worker_count);
    connect(settings_view_, &settings::SettingsWidget::default_stress_minutes_changed,
            benchmark_view_, &benchmark::BenchmarkWidget::set_default_stress_minutes);
    connect(settings_view_, &settings::SettingsWidget::history_retention_changed,
            history_view_, &history::HistoryWidget::set_retention_limit);
    connect(settings_view_, &settings::SettingsWidget::monitoring_settings_changed,
            benchmark_view_, &benchmark::BenchmarkWidget::set_monitoring_enabled);
}

void MainWindow::navigate_to(int index) {
    if (index >= 0 && index < stack_->count()) {
        stack_->setCurrentIndex(index);
        if (static_cast<size_t>(index) < nav_buttons_.size()) {
            nav_buttons_[static_cast<size_t>(index)]->setChecked(true);
        }
    }
}

void MainWindow::on_benchmark_finished(const core::benchmark::BenchmarkSessionResult& result) {
    benchmark_view_->on_benchmark_finished();
    dashboard_view_->update_last_benchmark(result);
    results_view_->display_result(result, sys_summary_, last_config_);
    history_view_->add_entry(result, sys_summary_, last_config_);

    if (result.session_status == core::benchmark::ValidationStatus::Passed) {
        navigate_to(2); // Automatically show Results on completion
    }
}

} // namespace cpu_benchmark::ui
