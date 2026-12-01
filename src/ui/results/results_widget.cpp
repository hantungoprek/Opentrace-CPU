#include "ui/results/results_widget.hpp"

#include <QFileDialog>
#include <QFrame>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QMessageBox>
#include <QVBoxLayout>
#include "core/storage/csv_export.hpp"
#include "core/storage/json_export.hpp"
#include "core/storage/result_storage.hpp"

namespace cpu_benchmark::ui::results {

ResultsWidget::ResultsWidget(QWidget* parent)
    : QWidget(parent) {
    auto* main_layout = new QVBoxLayout(this);
    main_layout->setContentsMargins(24, 24, 24, 24);
    main_layout->setSpacing(16);

    auto* header_layout = new QHBoxLayout();
    auto* title = new QLabel("Benchmark Results");
    title->setObjectName("PageTitle");
    header_layout->addWidget(title);
    header_layout->addStretch();

    export_json_btn_ = new QPushButton("Export JSON");
    export_json_btn_->setObjectName("SecondaryButton");
    export_json_btn_->setEnabled(false);
    export_csv_btn_ = new QPushButton("Export CSV");
    export_csv_btn_->setObjectName("SecondaryButton");
    export_csv_btn_->setEnabled(false);

    header_layout->addWidget(export_json_btn_);
    header_layout->addWidget(export_csv_btn_);
    main_layout->addLayout(header_layout);

    connect(export_json_btn_, &QPushButton::clicked, this, &ResultsWidget::handle_export_json);
    connect(export_csv_btn_, &QPushButton::clicked, this, &ResultsWidget::handle_export_csv);

    // Status & Metadata Card
    auto* meta_card = new QFrame();
    meta_card->setObjectName("Card");
    auto* meta_layout = new QVBoxLayout(meta_card);
    meta_layout->setContentsMargins(16, 14, 16, 14);
    meta_layout->setSpacing(6);

    status_banner_label_ = new QLabel("No benchmark results available yet.");
    status_banner_label_->setObjectName("SectionTitle");
    meta_label_ = new QLabel("Run a Quick, Standard, or Stress test to view raw metrics.");
    meta_label_->setObjectName("MutedText");
    meta_label_->setWordWrap(true);

    meta_layout->addWidget(status_banner_label_);
    meta_layout->addWidget(meta_label_);
    main_layout->addWidget(meta_card);

    // Summary Table (Single-Core & Multi-Core Medians)
    auto* summary_lbl = new QLabel("Workload Summary (Raw Metrics)");
    summary_lbl->setObjectName("SectionTitle");
    main_layout->addWidget(summary_lbl);

    summary_table_ = new QTableWidget(0, 7);
    summary_table_->setHorizontalHeaderLabels({
        "Workload", "Unit", "Single-Core Median", "Multi-Core Median", "Workers", "Min / Max (MC)", "Validation"
    });
    summary_table_->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    summary_table_->setEditTriggers(QAbstractItemView::NoEditTriggers);
    summary_table_->setSelectionBehavior(QAbstractItemView::SelectRows);
    summary_table_->setAlternatingRowColors(true);
    summary_table_->setMaximumHeight(180);
    main_layout->addWidget(summary_table_);

    // Individual Runs Table
    auto* runs_lbl = new QLabel("Individual Measured Runs (Consistency)");
    runs_lbl->setObjectName("SectionTitle");
    main_layout->addWidget(runs_lbl);

    runs_table_ = new QTableWidget(0, 6);
    runs_table_->setHorizontalHeaderLabels({
        "Workload", "Phase", "Run #", "Elapsed (s)", "Raw Score", "Status"
    });
    runs_table_->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    runs_table_->setEditTriggers(QAbstractItemView::NoEditTriggers);
    runs_table_->setSelectionBehavior(QAbstractItemView::SelectRows);
    runs_table_->setAlternatingRowColors(true);
    main_layout->addWidget(runs_table_, 1);
}

void ResultsWidget::display_result(
    const core::benchmark::BenchmarkSessionResult& result,
    const core::system::SystemSummary& sys_info,
    const core::benchmark::BenchmarkConfig& config
) {
    using namespace core::benchmark;

    has_result_ = true;
    current_result_ = result;
    current_sys_info_ = sys_info;
    current_config_ = config;

    export_json_btn_->setEnabled(true);
    export_csv_btn_->setEnabled(true);

    QString mode_str = QString::fromStdString(result.mode).toUpper();
    QString status_str = QString::fromStdString(validation_status_to_string(result.session_status)).toUpper();
    QString note = (result.mode == "standard") ? "Official Standard Score" : "Informational (Not an official Standard score)";

    status_banner_label_->setText(QString("Mode: %1  |  Status: %2  |  %3")
        .arg(mode_str, status_str, note));

    meta_label_->setText(QString("Timestamp: %1  |  Total Duration: %2 s  |  CPU: %3  |  OS: %4 %5")
        .arg(QString::fromStdString(result.timestamp))
        .arg(result.total_elapsed_seconds, 0, 'f', 2)
        .arg(QString::fromStdString(sys_info.cpu.model_name))
        .arg(QString::fromStdString(sys_info.os.name))
        .arg(QString::fromStdString(sys_info.os.version)));

    summary_table_->setRowCount(0);
    runs_table_->setRowCount(0);

    const WorkloadResult* workloads[] = {
        &result.sieve_result,
        &result.matrix_result,
        &result.sha256_result
    };

    for (const auto* wl : workloads) {
        if (wl->workload_name.empty()) continue;

        int row = summary_table_->rowCount();
        summary_table_->insertRow(row);

        double mc_min = WorkloadResult::calculate_min(wl->multi_core_runs);
        double mc_max = WorkloadResult::calculate_max(wl->multi_core_runs);

        summary_table_->setItem(row, 0, new QTableWidgetItem(QString::fromStdString(wl->workload_name)));
        summary_table_->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(wl->unit)));
        summary_table_->setItem(row, 2, new QTableWidgetItem(
            wl->single_core_runs.empty() ? "-" : QString::number(wl->single_core_median, 'f', 2)));
        summary_table_->setItem(row, 3, new QTableWidgetItem(
            wl->multi_core_runs.empty() ? "-" : QString::number(wl->multi_core_median, 'f', 2)));
        summary_table_->setItem(row, 4, new QTableWidgetItem(QString::number(wl->multi_core_workers)));
        summary_table_->setItem(row, 5, new QTableWidgetItem(
            wl->multi_core_runs.empty() ? "-" : QString("%1 / %2").arg(mc_min, 0, 'f', 2).arg(mc_max, 0, 'f', 2)));
        summary_table_->setItem(row, 6, new QTableWidgetItem(
            QString::fromStdString(validation_status_to_string(wl->overall_status))));

        auto append_runs = [&](const std::vector<RunMetric>& runs, const QString& phase) {
            for (const auto& r : runs) {
                int r_row = runs_table_->rowCount();
                runs_table_->insertRow(r_row);
                runs_table_->setItem(r_row, 0, new QTableWidgetItem(QString::fromStdString(wl->workload_name)));
                runs_table_->setItem(r_row, 1, new QTableWidgetItem(phase));
                runs_table_->setItem(r_row, 2, new QTableWidgetItem(QString::number(r.run_index)));
                runs_table_->setItem(r_row, 3, new QTableWidgetItem(QString::number(r.elapsed_seconds, 'f', 2)));
                runs_table_->setItem(r_row, 4, new QTableWidgetItem(
                    QString("%1 %2").arg(r.raw_score, 0, 'f', 2).arg(QString::fromStdString(r.unit))));
                runs_table_->setItem(r_row, 5, new QTableWidgetItem(
                    QString::fromStdString(validation_status_to_string(r.validation_status))));
            }
        };

        append_runs(wl->single_core_runs, "Single-Core");
        append_runs(wl->multi_core_runs, "Multi-Core");
    }
}

void ResultsWidget::handle_export_json() {
    if (!has_result_) return;
    QString default_name = QString::fromStdString(core::storage::ResultStorage::make_default_filename("json"));
    QString path = QFileDialog::getSaveFileName(this, "Export Benchmark Report (JSON)", default_name, "JSON Files (*.json)");
    if (path.isEmpty()) return;

    std::string err;
    if (core::storage::JsonExporter::export_to_file(path.toStdString(), current_result_, current_sys_info_, current_config_, err)) {
        QMessageBox::information(this, "Export Successful", QString("Report saved to:\n%1").arg(path));
    } else {
        QMessageBox::warning(this, "Export Failed", QString::fromStdString(err));
    }
}

void ResultsWidget::handle_export_csv() {
    if (!has_result_) return;
    QString default_name = QString::fromStdString(core::storage::ResultStorage::make_default_filename("csv"));
    QString path = QFileDialog::getSaveFileName(this, "Export Benchmark Report (CSV)", default_name, "CSV Files (*.csv)");
    if (path.isEmpty()) return;

    std::string err;
    if (core::storage::CsvExporter::export_to_file(path.toStdString(), current_result_, current_sys_info_, err)) {
        QMessageBox::information(this, "Export Successful", QString("CSV saved to:\n%1").arg(path));
    } else {
        QMessageBox::warning(this, "Export Failed", QString::fromStdString(err));
    }
}

} // namespace cpu_benchmark::ui::results
