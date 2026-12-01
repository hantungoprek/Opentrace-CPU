#include "ui/about/about_widget.hpp"

#include <QFrame>
#include <QLabel>
#include <QVBoxLayout>

namespace cpu_benchmark::ui::about {

AboutWidget::AboutWidget(QWidget* parent)
    : QWidget(parent) {
    auto* main_layout = new QVBoxLayout(this);
    main_layout->setContentsMargins(24, 24, 24, 24);
    main_layout->setSpacing(16);

    auto* title = new QLabel("About CPU Benchmark");
    title->setObjectName("PageTitle");
    main_layout->addWidget(title);

    auto* card = new QFrame();
    card->setObjectName("Card");
    auto* layout = new QVBoxLayout(card);
    layout->setContentsMargins(20, 20, 20, 20);
    layout->setSpacing(12);

    auto* app_info = new QLabel("CPU Benchmark v1.0.0  |  Benchmark Profile v1.0");
    app_info->setObjectName("SectionTitle");
    layout->addWidget(app_info);

    auto* methodology = new QLabel(
        "<b>Methodology & Workloads:</b><br>"
        "• <b>Sieve of Eratosthenes:</b> Integer prime calculation up to 50,000,000 (iterations/s).<br>"
        "• <b>Matrix Multiplication:</b> 512×512 double-precision (FP64) GEMM (GFLOPS).<br>"
        "• <b>SHA-256 Hashing:</b> NIST FIPS 180-4 cryptographic hashing over a 1 MiB synthetic buffer (MB/s).<br><br>"
        "<b>Privacy Guarantee:</b><br>"
        "Offline-first desktop application. Zero network calls, zero telemetry, no accounts, and no cloud uploads.<br><br>"
        "<b>Disclaimer:</b><br>"
        "This application measures synthetic CPU workloads. Results do not represent all real-world CPU performance "
        "and are affected by hardware, cooling, power policy, OS, compiler, background tasks, and workload implementation."
    );
    methodology->setWordWrap(true);
    layout->addWidget(methodology);

    main_layout->addWidget(card);
    main_layout->addStretch();
}

} // namespace cpu_benchmark::ui::about
