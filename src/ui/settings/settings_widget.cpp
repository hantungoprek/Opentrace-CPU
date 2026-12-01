#include "ui/settings/settings_widget.hpp"

#include <QFrame>
#include <QGridLayout>
#include <QLabel>
#include <QVBoxLayout>

namespace cpu_benchmark::ui::settings {

SettingsWidget::SettingsWidget(uint32_t max_logical_cores, QWidget* parent)
    : QWidget(parent) {
    auto* main_layout = new QVBoxLayout(this);
    main_layout->setContentsMargins(24, 24, 24, 24);
    main_layout->setSpacing(16);

    auto* title = new QLabel("Settings");
    title->setObjectName("PageTitle");
    main_layout->addWidget(title);

    auto* card = new QFrame();
    card->setObjectName("Card");
    auto* layout = new QVBoxLayout(card);
    layout->setContentsMargins(16, 16, 16, 16);
    layout->setSpacing(12);

    auto* grid = new QGridLayout();
    grid->setSpacing(12);

    theme_combo_ = new QComboBox();
    theme_combo_->addItem("Dark (Default)", static_cast<int>(common::AppTheme::Dark));
    theme_combo_->addItem("Light", static_cast<int>(common::AppTheme::Light));
    theme_combo_->addItem("System", static_cast<int>(common::AppTheme::System));

    default_mode_combo_ = new QComboBox();
    default_mode_combo_->addItem("Standard Benchmark (Official)", static_cast<int>(core::benchmark::BenchmarkMode::Standard));
    default_mode_combo_->addItem("Quick Test", static_cast<int>(core::benchmark::BenchmarkMode::Quick));

    worker_spin_ = new QSpinBox();
    worker_spin_->setRange(0, static_cast<int>(max_logical_cores > 0 ? max_logical_cores : 1));
    worker_spin_->setValue(0);
    worker_spin_->setSpecialValueText("Auto (All logical cores)");

    stress_duration_combo_ = new QComboBox();
    stress_duration_combo_->addItem("10 Minutes", 10);
    stress_duration_combo_->addItem("20 Minutes", 20);
    stress_duration_combo_->addItem("30 Minutes", 30);

    retention_spin_ = new QSpinBox();
    retention_spin_->setRange(5, 500);
    retention_spin_->setValue(50);

    grid->addWidget(new QLabel("Application Theme:"), 0, 0);
    grid->addWidget(theme_combo_, 0, 1);
    grid->addWidget(new QLabel("Default Benchmark Mode:"), 1, 0);
    grid->addWidget(default_mode_combo_, 1, 1);
    grid->addWidget(new QLabel("Default Worker Count:"), 2, 0);
    grid->addWidget(worker_spin_, 2, 1);
    grid->addWidget(new QLabel("Default Stress Duration:"), 3, 0);
    grid->addWidget(stress_duration_combo_, 3, 1);
    grid->addWidget(new QLabel("History Retention Limit:"), 4, 0);
    grid->addWidget(retention_spin_, 4, 1);
    grid->setColumnStretch(1, 1);
    layout->addLayout(grid);

    cb_cpu_monitor_ = new QCheckBox("Enable CPU Utilization Monitoring");
    cb_cpu_monitor_->setChecked(true);
    cb_temp_monitor_ = new QCheckBox("Enable Temperature Sensor Monitoring (when available)");
    cb_temp_monitor_->setChecked(true);
    cb_stress_confirm_ = new QCheckBox("Require confirmation before starting Stress Test");
    cb_stress_confirm_->setChecked(true);

    layout->addWidget(cb_cpu_monitor_);
    layout->addWidget(cb_temp_monitor_);
    layout->addWidget(cb_stress_confirm_);

    auto* profile_note = new QLabel(
        "Standard Profile Policy (v1.0): Standard benchmark parameters (3s warm-up, 15s SC / 30s MC × 3 runs) "
        "are locked and read-only to preserve cross-platform fairness."
    );
    profile_note->setObjectName("MutedText");
    profile_note->setWordWrap(true);
    layout->addWidget(profile_note);

    main_layout->addWidget(card);
    main_layout->addStretch();

    connect(theme_combo_, QOverload<int>::of(&QComboBox::currentIndexChanged), this, [this]() {
        auto theme = static_cast<common::AppTheme>(theme_combo_->currentData().toInt());
        emit theme_changed(theme);
    });
    connect(worker_spin_, QOverload<int>::of(&QSpinBox::valueChanged), this, [this](int val) {
        emit default_worker_count_changed(static_cast<uint32_t>(val));
    });
    connect(stress_duration_combo_, QOverload<int>::of(&QComboBox::currentIndexChanged), this, [this]() {
        emit default_stress_minutes_changed(stress_duration_combo_->currentData().toInt());
    });
    connect(retention_spin_, QOverload<int>::of(&QSpinBox::valueChanged), this, [this](int val) {
        emit history_retention_changed(val);
    });
    auto emit_monitor = [this]() {
        emit monitoring_settings_changed(cb_cpu_monitor_->isChecked(), cb_temp_monitor_->isChecked());
    };
    connect(cb_cpu_monitor_, &QCheckBox::toggled, this, emit_monitor);
    connect(cb_temp_monitor_, &QCheckBox::toggled, this, emit_monitor);
}

} // namespace cpu_benchmark::ui::settings
