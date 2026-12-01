#include "ui/history/history_widget.hpp"

#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QVBoxLayout>

namespace cpu_benchmark::ui::history {

HistoryWidget::HistoryWidget(QWidget* parent)
    : QWidget(parent) {
    auto* main_layout = new QVBoxLayout(this);
    main_layout->setContentsMargins(24, 24, 24, 24);
    main_layout->setSpacing(16);

    auto* header_layout = new QHBoxLayout();
    auto* title = new QLabel("Benchmark History");
    title->setObjectName("PageTitle");
    header_layout->addWidget(title);
    header_layout->addStretch();

    view_btn_ = new QPushButton("View Selected");
    view_btn_->setObjectName("PrimaryButton");
    view_btn_->setEnabled(false);

    clear_btn_ = new QPushButton("Clear History");
    clear_btn_->setObjectName("DangerButton");
    clear_btn_->setEnabled(false);

    header_layout->addWidget(view_btn_);
    header_layout->addWidget(clear_btn_);
    main_layout->addLayout(header_layout);

    auto* note = new QLabel(QString("Local JSON history directory: %1")
        .arg(QString::fromStdString(storage_.history_directory())));
    note->setObjectName("MutedText");
    note->setWordWrap(true);
    main_layout->addWidget(note);

    table_ = new QTableWidget(0, 8);
    table_->setHorizontalHeaderLabels({
        "Timestamp", "CPU", "OS", "Mode", "Sieve (SC/MC)", "Matrix GFLOPS (SC/MC)", "SHA-256 MB/s (SC/MC)", "Status"
    });
    table_->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table_->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table_->setSelectionBehavior(QAbstractItemView::SelectRows);
    table_->setSelectionMode(QAbstractItemView::SingleSelection);
    table_->setAlternatingRowColors(true);
    main_layout->addWidget(table_, 1);

    connect(table_, &QTableWidget::itemSelectionChanged, this, [this]() {
        view_btn_->setEnabled(!table_->selectedItems().isEmpty());
    });
    connect(table_, &QTableWidget::cellDoubleClicked, this, &HistoryWidget::handle_row_double_clicked);
    connect(view_btn_, &QPushButton::clicked, this, [this]() {
        int row = table_->currentRow();
        if (row >= 0 && static_cast<size_t>(row) < entries_.size()) {
            emit view_result_requested(entries_[static_cast<size_t>(row)].result, entries_[static_cast<size_t>(row)].sys_info);
        }
    });
    connect(clear_btn_, &QPushButton::clicked, this, &HistoryWidget::clear_history);

    load_from_storage();
}

void HistoryWidget::load_from_storage() {
    entries_.clear();
    auto stored = storage_.load_history(retention_limit_);
    for (auto& s : stored) {
        entries_.push_back(HistoryEntry{std::move(s.result), std::move(s.sys_info)});
    }
    refresh_table();
}

void HistoryWidget::add_entry(
    const core::benchmark::BenchmarkSessionResult& result,
    const core::system::SystemSummary& sys_info,
    const core::benchmark::BenchmarkConfig& config
) {
    std::string err;
    (void)storage_.save_report(result, sys_info, config, retention_limit_, err);

    entries_.insert(entries_.begin(), HistoryEntry{result, sys_info});
    if (retention_limit_ > 0 && static_cast<int>(entries_.size()) > retention_limit_) {
        entries_.resize(static_cast<size_t>(retention_limit_));
    }
    refresh_table();
}

void HistoryWidget::set_retention_limit(int limit) {
    retention_limit_ = limit > 0 ? limit : 50;
    storage_.enforce_retention(retention_limit_);
    if (static_cast<int>(entries_.size()) > retention_limit_) {
        entries_.resize(static_cast<size_t>(retention_limit_));
        refresh_table();
    }
}

void HistoryWidget::clear_history() {
    std::string err;
    (void)storage_.clear_history(err);
    entries_.clear();
    refresh_table();
}

void HistoryWidget::handle_row_double_clicked(int row, int /*column*/) {
    if (row >= 0 && static_cast<size_t>(row) < entries_.size()) {
        emit view_result_requested(entries_[static_cast<size_t>(row)].result, entries_[static_cast<size_t>(row)].sys_info);
    }
}

void HistoryWidget::refresh_table() {
    table_->setRowCount(0);
    for (const auto& entry : entries_) {
        int row = table_->rowCount();
        table_->insertRow(row);

        const auto& r = entry.result;
        table_->setItem(row, 0, new QTableWidgetItem(QString::fromStdString(r.timestamp)));
        table_->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(entry.sys_info.cpu.model_name)));
        table_->setItem(row, 2, new QTableWidgetItem(
            QString("%1 %2").arg(QString::fromStdString(entry.sys_info.os.name),
                                 QString::fromStdString(entry.sys_info.os.version))));
        table_->setItem(row, 3, new QTableWidgetItem(QString::fromStdString(r.mode).toUpper()));
        table_->setItem(row, 4, new QTableWidgetItem(
            QString("%1 / %2").arg(r.sieve_result.single_core_median, 0, 'f', 1)
                              .arg(r.sieve_result.multi_core_median, 0, 'f', 1)));
        table_->setItem(row, 5, new QTableWidgetItem(
            QString("%1 / %2").arg(r.matrix_result.single_core_median, 0, 'f', 2)
                              .arg(r.matrix_result.multi_core_median, 0, 'f', 2)));
        table_->setItem(row, 6, new QTableWidgetItem(
            QString("%1 / %2").arg(r.sha256_result.single_core_median, 0, 'f', 1)
                              .arg(r.sha256_result.multi_core_median, 0, 'f', 1)));
        table_->setItem(row, 7, new QTableWidgetItem(
            QString::fromStdString(core::benchmark::validation_status_to_string(r.session_status))));
    }

    clear_btn_->setEnabled(!entries_.empty());
    view_btn_->setEnabled(!entries_.empty() && !table_->selectedItems().isEmpty());
}

} // namespace cpu_benchmark::ui::history
