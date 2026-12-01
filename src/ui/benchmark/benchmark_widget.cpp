#include "ui/benchmark/benchmark_widget.hpp"

#include <QFrame>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QVBoxLayout>

namespace cpu_benchmark::ui::benchmark {

BenchmarkWidget::BenchmarkWidget(uint32_t max_logical_cores, QWidget* parent)
    : QWidget(parent), max_logical_cores_(max_logical_cores > 0 ? max_logical_cores : 1) {
    auto* main_layout = new QVBoxLayout(this);
    main_layout->setContentsMargins(24, 24, 24, 24);
    main_layout->setSpacing(16);

    auto* title = new QLabel("Benchmark Execution");
    title->setObjectName("PageTitle");
    main_layout->addWidget(title);

    // Configuration Card
    auto* config_card = new QFrame();
    config_card->setObjectName("Card");
    auto* config_layout = new QVBoxLayout(config_card);
    config_layout->setContentsMargins(16, 16, 16, 16);
    config_layout->setSpacing(12);

    auto* cfg_title = new QLabel("Test Configuration");
    cfg_title->setObjectName("SectionTitle");
    config_layout->addWidget(cfg_title);

    auto* grid = new QGridLayout();
    grid->setSpacing(10);

    mode_combo_ = new QComboBox();
    mode_combo_->addItem("Standard Benchmark (Official)", static_cast<int>(core::benchmark::BenchmarkMode::Standard));
    mode_combo_->addItem("Quick Test (Informational)", static_cast<int>(core::benchmark::BenchmarkMode::Quick));
    mode_combo_->addItem("Stress Test (Sustained)", static_cast<int>(core::benchmark::BenchmarkMode::Stress));

    worker_spin_ = new QSpinBox();
    worker_spin_->setRange(0, static_cast<int>(max_logical_cores_));
    worker_spin_->setValue(0);
    worker_spin_->setSpecialValueText(QString("Auto (%1 logical)").arg(max_logical_cores_));

    stress_duration_combo_ = new QComboBox();
    stress_duration_combo_->addItem("10 Minutes", 600);
    stress_duration_combo_->addItem("20 Minutes", 1200);
    stress_duration_combo_->addItem("30 Minutes", 1800);

    stress_workload_combo_ = new QComboBox();
    stress_workload_combo_->addItem("Matrix Multiplication (FP64)", "matrix");
    stress_workload_combo_->addItem("Sieve of Eratosthenes", "sieve");
    stress_workload_combo_->addItem("SHA-256 Hashing", "sha256");

    grid->addWidget(new QLabel("Mode:"), 0, 0);
    grid->addWidget(mode_combo_, 0, 1);
    grid->addWidget(new QLabel("Multi-Core Workers:"), 0, 2);
    grid->addWidget(worker_spin_, 0, 3);

    grid->addWidget(new QLabel("Stress Duration:"), 1, 0);
    grid->addWidget(stress_duration_combo_, 1, 1);
    grid->addWidget(new QLabel("Stress Workload:"), 1, 2);
    grid->addWidget(stress_workload_combo_, 1, 3);
    config_layout->addLayout(grid);

    // Workload checkboxes (for Quick / Standard)
    auto* wl_layout = new QHBoxLayout();
    wl_layout->addWidget(new QLabel("Workloads:"));
    cb_sieve_ = new QCheckBox("Sieve of Eratosthenes");
    cb_matrix_ = new QCheckBox("Matrix Multiplication (FP64)");
    cb_sha256_ = new QCheckBox("SHA-256");
    cb_sieve_->setChecked(true);
    cb_matrix_->setChecked(true);
    cb_sha256_->setChecked(true);
    wl_layout->addWidget(cb_sieve_);
    wl_layout->addWidget(cb_matrix_);
    wl_layout->addWidget(cb_sha256_);
    wl_layout->addStretch();
    config_layout->addLayout(wl_layout);

    estimate_label_ = new QLabel();
    estimate_label_->setObjectName("MutedText");
    config_layout->addWidget(estimate_label_);

    warning_label_ = new QLabel("Note: Close heavy background applications for consistent benchmark results.");
    warning_label_->setObjectName("MutedText");
    config_layout->addWidget(warning_label_);

    auto* btn_row = new QHBoxLayout();
    start_btn_ = new QPushButton("Start Benchmark");
    start_btn_->setObjectName("PrimaryButton");
    cancel_btn_ = new QPushButton("Cancel");
    cancel_btn_->setObjectName("DangerButton");
    cancel_btn_->setEnabled(false);

    btn_row->addWidget(start_btn_);
    btn_row->addWidget(cancel_btn_);
    btn_row->addStretch();
    config_layout->addLayout(btn_row);
    main_layout->addWidget(config_card);

    // Live Progress Card
    auto* prog_card = new QFrame();
    prog_card->setObjectName("Card");
    auto* prog_layout = new QVBoxLayout(prog_card);
    prog_layout->setContentsMargins(16, 16, 16, 16);
    prog_layout->setSpacing(10);

    auto* prog_title = new QLabel("Live Execution Status");
    prog_title->setObjectName("SectionTitle");
    prog_layout->addWidget(prog_title);

    auto* status_grid = new QGridLayout();
    status_grid->setSpacing(8);
    state_label_ = new QLabel("Idle");
    workload_label_ = new QLabel("-");
    phase_label_ = new QLabel("-");
    run_index_label_ = new QLabel("0 / 0");
    elapsed_label_ = new QLabel("0.0 s");
    remaining_label_ = new QLabel("-");
    active_workers_label_ = new QLabel(QString::number(max_logical_cores_));
    monitor_placeholder_label_ = new QLabel("CPU Usage: --%  |  Temp: Unavailable");
    monitor_placeholder_label_->setObjectName("MutedText");

    status_grid->addWidget(new QLabel("State:"), 0, 0);
    status_grid->addWidget(state_label_, 0, 1);
    status_grid->addWidget(new QLabel("Workload:"), 0, 2);
    status_grid->addWidget(workload_label_, 0, 3);

    status_grid->addWidget(new QLabel("Phase:"), 1, 0);
    status_grid->addWidget(phase_label_, 1, 1);
    status_grid->addWidget(new QLabel("Run:"), 1, 2);
    status_grid->addWidget(run_index_label_, 1, 3);

    status_grid->addWidget(new QLabel("Elapsed:"), 2, 0);
    status_grid->addWidget(elapsed_label_, 2, 1);
    status_grid->addWidget(new QLabel("Est. Remaining:"), 2, 2);
    status_grid->addWidget(remaining_label_, 2, 3);

    status_grid->addWidget(new QLabel("Multi-Core Workers:"), 3, 0);
    status_grid->addWidget(active_workers_label_, 3, 1);
    status_grid->addWidget(monitor_placeholder_label_, 3, 2, 1, 2);

    prog_layout->addLayout(status_grid);

    progress_bar_ = new QProgressBar();
    progress_bar_->setRange(0, 100);
    progress_bar_->setValue(0);
    prog_layout->addWidget(progress_bar_);

    status_msg_label_ = new QLabel("Ready to start.");
    status_msg_label_->setObjectName("MutedText");
    prog_layout->addWidget(status_msg_label_);

    main_layout->addWidget(prog_card);
    main_layout->addStretch();

    connect(mode_combo_, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &BenchmarkWidget::update_estimate_and_controls);
    connect(stress_duration_combo_, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &BenchmarkWidget::update_estimate_and_controls);
    connect(cb_sieve_, &QCheckBox::toggled, this, &BenchmarkWidget::update_estimate_and_controls);
    connect(cb_matrix_, &QCheckBox::toggled, this, &BenchmarkWidget::update_estimate_and_controls);
    connect(cb_sha256_, &QCheckBox::toggled, this, &BenchmarkWidget::update_estimate_and_controls);
    connect(worker_spin_, QOverload<int>::of(&QSpinBox::valueChanged), this, &BenchmarkWidget::update_estimate_and_controls);

    connect(start_btn_, &QPushButton::clicked, this, &BenchmarkWidget::handle_start_clicked);
    connect(cancel_btn_, &QPushButton::clicked, this, [this]() {
        cancel_btn_->setEnabled(false);
        status_msg_label_->setText("Cancellation requested, stopping workers safely...");
        emit cancel_requested();
    });

    monitor_timer_ = new QTimer(this);
    monitor_timer_->setInterval(1500);
    connect(monitor_timer_, &QTimer::timeout, this, &BenchmarkWidget::sample_monitoring);
    monitor_timer_->start();

    update_estimate_and_controls();
}

void BenchmarkWidget::set_monitoring_enabled(bool cpu_usage, bool temperature) {
    monitor_cpu_enabled_ = cpu_usage;
    monitor_temp_enabled_ = temperature;
    if (!monitor_cpu_enabled_ && !monitor_temp_enabled_) {
        monitor_placeholder_label_->setText("Monitoring disabled in Settings");
    } else {
        sample_monitoring();
    }
}

void BenchmarkWidget::sample_monitoring() {
    if (!monitor_cpu_enabled_ && !monitor_temp_enabled_) {
        return;
    }
    auto snap = system_monitor_.sample();
    QString cpu_str = "Disabled";
    if (monitor_cpu_enabled_) {
        cpu_str = snap.cpu_usage_available
            ? QString("%1%").arg(snap.cpu_usage_percent, 0, 'f', 1)
            : "Unavailable";
    }
    QString temp_str = "Disabled";
    if (monitor_temp_enabled_) {
        temp_str = snap.temperature_available
            ? QString("%1 °C (%2)").arg(snap.temperature_celsius, 0, 'f', 1).arg(QString::fromStdString(snap.temperature_source))
            : "Unavailable";
    }
    monitor_placeholder_label_->setText(QString("CPU Usage: %1  |  CPU Temp: %2").arg(cpu_str, temp_str));

    if (!is_running_ && monitor_cpu_enabled_ && snap.cpu_usage_available && snap.cpu_usage_percent > 30.0) {
        warning_label_->setText(QString("Warning: High background CPU load detected (%1%). Close other apps for accurate scoring.")
            .arg(snap.cpu_usage_percent, 0, 'f', 1));
    } else if (!is_running_) {
        warning_label_->setText("Note: Close heavy background applications for consistent benchmark results.");
    }
}

void BenchmarkWidget::set_mode(core::benchmark::BenchmarkMode mode) {
    int idx = mode_combo_->findData(static_cast<int>(mode));
    if (idx >= 0) {
        mode_combo_->setCurrentIndex(idx);
    }
}

void BenchmarkWidget::set_default_worker_count(uint32_t workers) {
    worker_spin_->setValue(static_cast<int>(workers));
}

void BenchmarkWidget::set_default_stress_minutes(int minutes) {
    int idx = stress_duration_combo_->findData(minutes * 60);
    if (idx >= 0) {
        stress_duration_combo_->setCurrentIndex(idx);
    }
}

void BenchmarkWidget::update_estimate_and_controls() {
    auto mode = static_cast<core::benchmark::BenchmarkMode>(mode_combo_->currentData().toInt());
    bool is_stress = (mode == core::benchmark::BenchmarkMode::Stress);
    bool is_standard = (mode == core::benchmark::BenchmarkMode::Standard);

    stress_duration_combo_->setEnabled(!is_running_ && is_stress);
    stress_workload_combo_->setEnabled(!is_running_ && is_stress);

    // Standard mode locks all 3 workloads as read-only official profile
    cb_sieve_->setEnabled(!is_running_ && !is_stress && !is_standard);
    cb_matrix_->setEnabled(!is_running_ && !is_stress && !is_standard);
    cb_sha256_->setEnabled(!is_running_ && !is_stress && !is_standard);
    if (is_standard) {
        cb_sieve_->setChecked(true);
        cb_matrix_->setChecked(true);
        cb_sha256_->setChecked(true);
    }

    core::benchmark::BenchmarkConfig cfg;
    if (mode == core::benchmark::BenchmarkMode::Standard) {
        cfg = core::benchmark::BenchmarkConfig::create_standard();
    } else if (mode == core::benchmark::BenchmarkMode::Quick) {
        cfg = core::benchmark::BenchmarkConfig::create_quick();
        cfg.run_sieve = cb_sieve_->isChecked();
        cfg.run_matrix = cb_matrix_->isChecked();
        cfg.run_sha256 = cb_sha256_->isChecked();
    } else {
        cfg = core::benchmark::BenchmarkConfig::create_stress(
            std::chrono::seconds(stress_duration_combo_->currentData().toInt()));
    }

    current_estimated_seconds_ = cfg.estimate_total_duration_seconds();
    int mins = static_cast<int>(current_estimated_seconds_) / 60;
    int secs = static_cast<int>(current_estimated_seconds_) % 60;
    estimate_label_->setText(QString("Estimated Duration: ~%1m %2s").arg(mins).arg(secs));

    uint32_t workers = worker_spin_->value() > 0 ? static_cast<uint32_t>(worker_spin_->value()) : max_logical_cores_;
    active_workers_label_->setText(QString::number(workers));

    bool any_selected = is_stress || cb_sieve_->isChecked() || cb_matrix_->isChecked() || cb_sha256_->isChecked();
    start_btn_->setEnabled(!is_running_ && any_selected);
}

void BenchmarkWidget::handle_start_clicked() {
    auto mode = static_cast<core::benchmark::BenchmarkMode>(mode_combo_->currentData().toInt());
    core::benchmark::BenchmarkConfig cfg;

    if (mode == core::benchmark::BenchmarkMode::Standard) {
        cfg = core::benchmark::BenchmarkConfig::create_standard();
    } else if (mode == core::benchmark::BenchmarkMode::Quick) {
        cfg = core::benchmark::BenchmarkConfig::create_quick();
        cfg.run_sieve = cb_sieve_->isChecked();
        cfg.run_matrix = cb_matrix_->isChecked();
        cfg.run_sha256 = cb_sha256_->isChecked();
    } else {
        cfg = core::benchmark::BenchmarkConfig::create_stress(
            std::chrono::seconds(stress_duration_combo_->currentData().toInt()));
        cfg.stress_workload = stress_workload_combo_->currentData().toString().toStdString();
    }

    cfg.worker_count = static_cast<uint32_t>(worker_spin_->value());

    is_running_ = true;
    mode_combo_->setEnabled(false);
    worker_spin_->setEnabled(false);
    cancel_btn_->setEnabled(true);
    progress_bar_->setValue(0);
    update_estimate_and_controls();

    emit start_requested(cfg);
}

void BenchmarkWidget::on_progress_updated(const core::benchmark::ProgressUpdate& update) {
    state_label_->setText(QString::fromStdString(core::benchmark::benchmark_state_to_string(update.state)));
    workload_label_->setText(QString::fromStdString(update.current_workload));
    phase_label_->setText(QString::fromStdString(update.phase));
    run_index_label_->setText(QString("%1 / %2").arg(update.current_run).arg(update.total_runs));
    elapsed_label_->setText(QString("%1 s").arg(update.elapsed_total_seconds, 0, 'f', 1));
    remaining_label_->setText(QString("%1 s").arg(update.estimated_remaining_seconds, 0, 'f', 1));
    status_msg_label_->setText(QString::fromStdString(update.status_message));

    if (current_estimated_seconds_ > 0.0) {
        int pct = static_cast<int>((update.elapsed_total_seconds / current_estimated_seconds_) * 100.0);
        if (pct > 99 && update.state != core::benchmark::BenchmarkState::Completed) {
            pct = 99;
        }
        progress_bar_->setValue(std::clamp(pct, 0, 100));
    }
}

void BenchmarkWidget::on_benchmark_finished() {
    is_running_ = false;
    mode_combo_->setEnabled(true);
    worker_spin_->setEnabled(true);
    cancel_btn_->setEnabled(false);
    progress_bar_->setValue(100);
    update_estimate_and_controls();
}

} // namespace cpu_benchmark::ui::benchmark
