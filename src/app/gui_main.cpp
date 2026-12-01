#include <QApplication>
#include "ui/common/theme_manager.hpp"
#include "ui/main_window.hpp"

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    app.setApplicationName("CPU Benchmark");
    app.setApplicationVersion("1.0.0");

    // Apply default dark theme
    cpu_benchmark::ui::common::ThemeManager::apply_theme(
        app, cpu_benchmark::ui::common::AppTheme::Dark);

    cpu_benchmark::ui::MainWindow window;
    window.show();

    return app.exec();
}
