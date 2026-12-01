#pragma once

#include <QLabel>
#include <QPushButton>
#include <QTableWidget>
#include <QWidget>
#include "core/benchmark/benchmark_config.hpp"
#include "core/benchmark/benchmark_result.hpp"
#include "core/system/system_info.hpp"

namespace cpu_benchmark::ui::results {

class ResultsWidget : public QWidget {
    Q_OBJECT

public:
    explicit ResultsWidget(QWidget* parent = nullptr);

    void display_result(
        const core::benchmark::BenchmarkSessionResult& result,
        const core::system::SystemSummary& sys_info,
        const core::benchmark::BenchmarkConfig& config = core::benchmark::BenchmarkConfig::create_standard()
    );

private slots:
    void handle_export_json();
    void handle_export_csv();

private:
    bool has_result_{false};
    core::benchmark::BenchmarkSessionResult current_result_{};
    core::system::SystemSummary current_sys_info_{};
    core::benchmark::BenchmarkConfig current_config_{};

    QLabel* status_banner_label_{nullptr};
    QLabel* meta_label_{nullptr};
    QTableWidget* summary_table_{nullptr};
    QTableWidget* runs_table_{nullptr};
    QPushButton* export_json_btn_{nullptr};
    QPushButton* export_csv_btn_{nullptr};
};

} // namespace cpu_benchmark::ui::results
