#pragma once

#include <QApplication>
#include <QString>

namespace cpu_benchmark::ui::common {

enum class AppTheme {
    Dark,
    Light,
    System
};

class ThemeManager {
public:
    static void apply_theme(QApplication& app, AppTheme theme);
    static QString theme_to_string(AppTheme theme);
    static AppTheme string_to_theme(const QString& str);
};

} // namespace cpu_benchmark::ui::common
