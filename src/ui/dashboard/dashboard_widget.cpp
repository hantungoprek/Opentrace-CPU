#include "ui/dashboard/dashboard_widget.hpp"

#include <QFrame>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QVBoxLayout>

namespace cpu_benchmark::ui::dashboard {

namespace {

QFrame* create_card(const QString& title) {
    auto* card = new QFrame();
    card->setObjectName("Card");
    auto* layout = new QVBoxLayout(card);
    layout->setContentsMargins(16, 16, 16, 16);
    layout->setSpacing(10);

    auto* title_lbl = new QLabel(title);
    title_lbl->setObjectName("SectionTitle");
    layout->addWidget(title_lbl);
    return card;
}

} // namespace

DashboardWidget::DashboardWidget(QWidget* parent)
    : QWidget(parent) {
    auto* main_layout = new QVBoxLayout(this);
    main_layout->setContentsMargins(24, 24, 24, 24);
    main_layout->setSpacing(18);

    auto* header_layout = new QHBoxLayout();
    auto* title = new QLabel("Dashboard");
    title->setObjectName("PageTitle");
    version_label_ = new QLabel("App v1.0.0  |  Benchmark Profile v1.0");
    version_label_->setObjectName("MutedText");
    header_layout->addWidget(title);
    header_layout->addStretch();
    header_layout->addWidget(version_label_);
    main_layout->addLayout(header_layout);

    // Top row: System & CPU cards
    auto* cards_layout = new QHBoxLayout();
    cards_layout->setSpacing(16);

    // CPU Card
    auto* cpu_card = create_card("Processor Identity");
    auto* cpu_grid = new QGridLayout();
    cpu_grid->setSpacing(8);
    cpu_model_label_ = new QLabel("Unavailable");
    cpu_arch_label_ = new QLabel("Unavailable");
    cpu_cores_label_ = new QLabel("Unavailable");
    cpu_freq_label_ = new QLabel("Unavailable");
    cpu_features_label_ = new QLabel("Unavailable");
    cpu_features_label_->setWordWrap(true);

    cpu_grid->addWidget(new QLabel("Model:"), 0, 0);
    cpu_grid->addWidget(cpu_model_label_, 0, 1);
    cpu_grid->addWidget(new QLabel("Architecture:"), 1, 0);
    cpu_grid->addWidget(cpu_arch_label_, 1, 1);
    cpu_grid->addWidget(new QLabel("Cores (Logical / Physical):"), 2, 0);
    cpu_grid->addWidget(cpu_cores_label_, 2, 1);
    cpu_grid->addWidget(new QLabel("Base Frequency:"), 3, 0);
    cpu_grid->addWidget(cpu_freq_label_, 3, 1);
    cpu_grid->addWidget(new QLabel("Instructions:"), 4, 0);
    cpu_grid->addWidget(cpu_features_label_, 4, 1);
    cpu_grid->setColumnStretch(1, 1);
    qobject_cast<QVBoxLayout*>(cpu_card->layout())->addLayout(cpu_grid);
    qobject_cast<QVBoxLayout*>(cpu_card->layout())->addStretch();

    // System Card
    auto* sys_card = create_card("System Environment");
    auto* sys_grid = new QGridLayout();
    sys_grid->setSpacing(8);
    os_label_ = new QLabel("Unavailable");
    ram_label_ = new QLabel("Unavailable");
    last_benchmark_label_ = new QLabel("No benchmark run yet in this session.");
    last_benchmark_label_->setWordWrap(true);

    sys_grid->addWidget(new QLabel("Operating System:"), 0, 0);
    sys_grid->addWidget(os_label_, 0, 1);
    sys_grid->addWidget(new QLabel("Total RAM:"), 1, 0);
    sys_grid->addWidget(ram_label_, 1, 1);
    sys_grid->addWidget(new QLabel("Last Benchmark:"), 2, 0);
    sys_grid->addWidget(last_benchmark_label_, 2, 1);
    sys_grid->setColumnStretch(1, 1);
    qobject_cast<QVBoxLayout*>(sys_card->layout())->addLayout(sys_grid);
    qobject_cast<QVBoxLayout*>(sys_card->layout())->addStretch();

    cards_layout->addWidget(cpu_card, 3);
    cards_layout->addWidget(sys_card, 2);
    main_layout->addLayout(cards_layout);

    // Quick Action Entry Points
    auto* action_card = create_card("Start CPU Benchmark");
    auto* action_desc = new QLabel(
        "Select a benchmark mode below. Standard mode runs 3 measured repetitions per workload "
        "with warm-up and cooldown intervals (~8-9 minutes) for official scoring."
    );
    action_desc->setObjectName("MutedText");
    action_desc->setWordWrap(true);
    qobject_cast<QVBoxLayout*>(action_card->layout())->addWidget(action_desc);

    auto* btn_layout = new QHBoxLayout();
    btn_layout->setSpacing(12);

    auto* quick_btn = new QPushButton("Quick Test (Informational)");
    quick_btn->setObjectName("SecondaryButton");
    quick_btn->setToolTip("1 measured run of 10s single-core and 10s multi-core per workload");

    auto* std_btn = new QPushButton("Standard Benchmark (Official)");
    std_btn->setObjectName("PrimaryButton");
    std_btn->setToolTip("Official 3-run median benchmark (~8-9 minutes)");

    auto* stress_btn = new QPushButton("Stress Test (Sustained)");
    stress_btn->setObjectName("SecondaryButton");
    stress_btn->setToolTip("Sustained 10, 20, or 30 minute workload observation");

    connect(quick_btn, &QPushButton::clicked, this, [this]() {
        emit launch_benchmark_requested(core::benchmark::BenchmarkMode::Quick);
    });
    connect(std_btn, &QPushButton::clicked, this, [this]() {
        emit launch_benchmark_requested(core::benchmark::BenchmarkMode::Standard);
    });
    connect(stress_btn, &QPushButton::clicked, this, [this]() {
        emit launch_benchmark_requested(core::benchmark::BenchmarkMode::Stress);
    });

    btn_layout->addWidget(std_btn);
    btn_layout->addWidget(quick_btn);
    btn_layout->addWidget(stress_btn);
    btn_layout->addStretch();
    qobject_cast<QVBoxLayout*>(action_card->layout())->addLayout(btn_layout);

    main_layout->addWidget(action_card);
    main_layout->addStretch();
}

void DashboardWidget::set_system_summary(const core::system::SystemSummary& summary) {
    cpu_model_label_->setText(QString::fromStdString(summary.cpu.model_name));
    cpu_arch_label_->setText(QString::fromStdString(summary.cpu.architecture));
    cpu_cores_label_->setText(QString("%1 logical / %2 physical")
        .arg(summary.cpu.logical_processors)
        .arg(QString::fromStdString(summary.cpu.physical_cores)));
    cpu_freq_label_->setText(QString::fromStdString(summary.cpu.base_frequency));
    cpu_features_label_->setText(QString::fromStdString(summary.features.to_string()));

    QString os_str = QString("%1 %2 (%3)")
        .arg(QString::fromStdString(summary.os.name))
        .arg(QString::fromStdString(summary.os.version))
        .arg(QString::fromStdString(summary.os.architecture));
    if (summary.os.is_virtualized) {
        os_str += " [VM]";
    }
    os_label_->setText(os_str);
    ram_label_->setText(QString::fromStdString(summary.memory.total_formatted));
}

void DashboardWidget::update_last_benchmark(const core::benchmark::BenchmarkSessionResult& result) {
    QString status = QString::fromStdString(core::benchmark::validation_status_to_string(result.session_status));
    QString mode = QString::fromStdString(result.mode);
    last_benchmark_label_->setText(QString("%1 (%2) — %3s")
        .arg(mode.toUpper())
        .arg(status)
        .arg(result.total_elapsed_seconds, 0, 'f', 1));
}

} // namespace cpu_benchmark::ui::dashboard
