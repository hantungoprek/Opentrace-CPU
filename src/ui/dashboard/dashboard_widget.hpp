#pragma once

#include <QLabel>
#include <QPushButton>
#include <QWidget>
#include "core/benchmark/benchmark_config.hpp"
#include "core/benchmark/benchmark_result.hpp"
#include "core/system/system_info.hpp"

namespace cpu_benchmark::ui::dashboard {

class DashboardWidget : public QWidget {
    Q_OBJECT

public:
    explicit DashboardWidget(QWidget* parent = nullptr);

    void set_system_summary(const core::system::SystemSummary& summary);
    void update_last_benchmark(const core::benchmark::BenchmarkSessionResult& result);

signals:
    void launch_benchmark_requested(cpu_benchmark::core::benchmark::BenchmarkMode mode);

private:
    QLabel* cpu_model_label_{nullptr};
    QLabel* cpu_arch_label_{nullptr};
    QLabel* cpu_cores_label_{nullptr};
    QLabel* cpu_freq_label_{nullptr};
    QLabel* cpu_features_label_{nullptr};
    QLabel* os_label_{nullptr};
    QLabel* ram_label_{nullptr};
    QLabel* version_label_{nullptr};
    QLabel* last_benchmark_label_{nullptr};
};

} // namespace cpu_benchmark::ui::dashboard
