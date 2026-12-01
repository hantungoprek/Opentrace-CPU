#pragma once

#include <QCheckBox>
#include <QComboBox>
#include <QSpinBox>
#include <QWidget>
#include "core/benchmark/benchmark_config.hpp"
#include "ui/common/theme_manager.hpp"

namespace cpu_benchmark::ui::settings {

class SettingsWidget : public QWidget {
    Q_OBJECT

public:
    explicit SettingsWidget(uint32_t max_logical_cores, QWidget* parent = nullptr);

signals:
    void theme_changed(cpu_benchmark::ui::common::AppTheme theme);
    void default_worker_count_changed(uint32_t workers);
    void default_stress_minutes_changed(int minutes);
    void history_retention_changed(int limit);
    void monitoring_settings_changed(bool cpu_usage, bool temperature);

private:
    QComboBox* theme_combo_{nullptr};
    QComboBox* default_mode_combo_{nullptr};
    QSpinBox* worker_spin_{nullptr};
    QComboBox* stress_duration_combo_{nullptr};
    QSpinBox* retention_spin_{nullptr};
    QCheckBox* cb_cpu_monitor_{nullptr};
    QCheckBox* cb_temp_monitor_{nullptr};
    QCheckBox* cb_stress_confirm_{nullptr};
};

} // namespace cpu_benchmark::ui::settings
