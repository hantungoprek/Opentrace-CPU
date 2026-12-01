#pragma once

#include <QCheckBox>
#include <QComboBox>
#include <QLabel>
#include <QProgressBar>
#include <QPushButton>
#include <QSpinBox>
#include <QTimer>
#include <QWidget>
#include "core/benchmark/benchmark_config.hpp"
#include "core/benchmark/benchmark_state.hpp"
#include "core/monitoring/system_monitor.hpp"

namespace cpu_benchmark::ui::benchmark {

class BenchmarkWidget : public QWidget {
    Q_OBJECT

public:
    explicit BenchmarkWidget(uint32_t max_logical_cores, QWidget* parent = nullptr);

    void set_mode(core::benchmark::BenchmarkMode mode);
    void set_default_worker_count(uint32_t workers);
    void set_default_stress_minutes(int minutes);
    void set_monitoring_enabled(bool cpu_usage, bool temperature);

    void on_progress_updated(const core::benchmark::ProgressUpdate& update);
    void on_benchmark_finished();

signals:
    void start_requested(const cpu_benchmark::core::benchmark::BenchmarkConfig& config);
    void cancel_requested();

private slots:
    void update_estimate_and_controls();
    void handle_start_clicked();
    void sample_monitoring();

private:
    uint32_t max_logical_cores_{1};
    double current_estimated_seconds_{0.0};
    bool is_running_{false};
    bool monitor_cpu_enabled_{true};
    bool monitor_temp_enabled_{true};
    core::monitoring::SystemMonitor system_monitor_;
    QTimer* monitor_timer_{nullptr};

    QComboBox* mode_combo_{nullptr};
    QSpinBox* worker_spin_{nullptr};
    QComboBox* stress_duration_combo_{nullptr};
    QComboBox* stress_workload_combo_{nullptr};
    QCheckBox* cb_sieve_{nullptr};
    QCheckBox* cb_matrix_{nullptr};
    QCheckBox* cb_sha256_{nullptr};
    QLabel* estimate_label_{nullptr};
    QLabel* warning_label_{nullptr};

    QPushButton* start_btn_{nullptr};
    QPushButton* cancel_btn_{nullptr};

    // Live execution status
    QLabel* state_label_{nullptr};
    QLabel* workload_label_{nullptr};
    QLabel* phase_label_{nullptr};
    QLabel* run_index_label_{nullptr};
    QLabel* elapsed_label_{nullptr};
    QLabel* remaining_label_{nullptr};
    QLabel* active_workers_label_{nullptr};
    QLabel* status_msg_label_{nullptr};
    QLabel* monitor_placeholder_label_{nullptr};
    QProgressBar* progress_bar_{nullptr};
};

} // namespace cpu_benchmark::ui::benchmark
