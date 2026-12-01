#pragma once

#include <QPushButton>
#include <QTableWidget>
#include <QWidget>
#include <vector>
#include "core/benchmark/benchmark_config.hpp"
#include "core/benchmark/benchmark_result.hpp"
#include "core/storage/result_storage.hpp"
#include "core/system/system_info.hpp"

namespace cpu_benchmark::ui::history {

struct HistoryEntry {
    core::benchmark::BenchmarkSessionResult result;
    core::system::SystemSummary sys_info;
};

class HistoryWidget : public QWidget {
    Q_OBJECT

public:
    explicit HistoryWidget(QWidget* parent = nullptr);

    void add_entry(
        const core::benchmark::BenchmarkSessionResult& result,
        const core::system::SystemSummary& sys_info,
        const core::benchmark::BenchmarkConfig& config = core::benchmark::BenchmarkConfig::create_standard()
    );
    void set_retention_limit(int limit);

signals:
    void view_result_requested(
        const cpu_benchmark::core::benchmark::BenchmarkSessionResult& result,
        const cpu_benchmark::core::system::SystemSummary& sys_info
    );

private slots:
    void clear_history();
    void handle_row_double_clicked(int row, int column);

private:
    void load_from_storage();
    void refresh_table();

    int retention_limit_{50};
    core::storage::ResultStorage storage_;
    std::vector<HistoryEntry> entries_;
    QTableWidget* table_{nullptr};
    QPushButton* view_btn_{nullptr};
    QPushButton* clear_btn_{nullptr};
};

} // namespace cpu_benchmark::ui::history
