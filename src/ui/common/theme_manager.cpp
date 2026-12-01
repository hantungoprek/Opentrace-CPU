#include "ui/common/theme_manager.hpp"

#include <QColor>
#include <QPalette>
#include <QStyleFactory>
#include <QStyleHints>

namespace cpu_benchmark::ui::common {

namespace {

QString build_stylesheet(bool is_dark) {
    if (is_dark) {
        return R"(
            QMainWindow, QWidget {
                background-color: #121417;
                color: #E6EAF0;
                font-family: -apple-system, BlinkMacSystemFont, "Segoe UI", Roboto, sans-serif;
                font-size: 13px;
            }
            QFrame#Sidebar {
                background-color: #181B20;
                border-right: 1px solid #2A2F38;
            }
            QPushButton#NavButton {
                text-align: left;
                padding: 10px 16px;
                border: none;
                border-radius: 6px;
                color: #9AA4B2;
                background-color: transparent;
                font-weight: 500;
            }
            QPushButton#NavButton:hover {
                background-color: #22262E;
                color: #E6EAF0;
            }
            QPushButton#NavButton:checked {
                background-color: #2563EB;
                color: #FFFFFF;
                font-weight: 600;
            }
            QFrame#Card {
                background-color: #1A1D23;
                border: 1px solid #2A2F38;
                border-radius: 8px;
            }
            QLabel#PageTitle {
                font-size: 20px;
                font-weight: 600;
                color: #F3F5F8;
            }
            QLabel#SectionTitle {
                font-size: 14px;
                font-weight: 600;
                color: #CBD5E1;
            }
            QLabel#MutedText {
                color: #8B95A5;
            }
            QPushButton#PrimaryButton {
                background-color: #2563EB;
                color: #FFFFFF;
                border: none;
                border-radius: 6px;
                padding: 8px 18px;
                font-weight: 600;
            }
            QPushButton#PrimaryButton:hover {
                background-color: #1D4ED8;
            }
            QPushButton#PrimaryButton:disabled {
                background-color: #2A2F38;
                color: #64748B;
            }
            QPushButton#DangerButton {
                background-color: #DC2626;
                color: #FFFFFF;
                border: none;
                border-radius: 6px;
                padding: 8px 18px;
                font-weight: 600;
            }
            QPushButton#DangerButton:hover {
                background-color: #B91C1C;
            }
            QPushButton#DangerButton:disabled {
                background-color: #2A2F38;
                color: #64748B;
            }
            QPushButton#SecondaryButton {
                background-color: #22262E;
                color: #E6EAF0;
                border: 1px solid #333944;
                border-radius: 6px;
                padding: 8px 16px;
            }
            QPushButton#SecondaryButton:hover {
                background-color: #2C313C;
            }
            QProgressBar {
                background-color: #22262E;
                border: 1px solid #2A2F38;
                border-radius: 4px;
                text-align: center;
                height: 20px;
                color: #FFFFFF;
            }
            QProgressBar::chunk {
                background-color: #2563EB;
                border-radius: 3px;
            }
            QTableWidget {
                background-color: #1A1D23;
                alternate-background-color: #1E2229;
                border: 1px solid #2A2F38;
                gridline-color: #2A2F38;
                border-radius: 6px;
            }
            QHeaderView::section {
                background-color: #22262E;
                color: #CBD5E1;
                padding: 6px 10px;
                border: none;
                border-bottom: 1px solid #2A2F38;
                font-weight: 600;
            }
            QComboBox, QSpinBox, QLineEdit {
                background-color: #22262E;
                border: 1px solid #333944;
                border-radius: 5px;
                padding: 5px 10px;
                color: #E6EAF0;
            }
        )";
    } else {
        return R"(
            QMainWindow, QWidget {
                background-color: #F8FAFC;
                color: #0F172A;
                font-family: -apple-system, BlinkMacSystemFont, "Segoe UI", Roboto, sans-serif;
                font-size: 13px;
            }
            QFrame#Sidebar {
                background-color: #FFFFFF;
                border-right: 1px solid #E2E8F0;
            }
            QPushButton#NavButton {
                text-align: left;
                padding: 10px 16px;
                border: none;
                border-radius: 6px;
                color: #475569;
                background-color: transparent;
                font-weight: 500;
            }
            QPushButton#NavButton:hover {
                background-color: #F1F5F9;
                color: #0F172A;
            }
            QPushButton#NavButton:checked {
                background-color: #2563EB;
                color: #FFFFFF;
                font-weight: 600;
            }
            QFrame#Card {
                background-color: #FFFFFF;
                border: 1px solid #E2E8F0;
                border-radius: 8px;
            }
            QLabel#PageTitle {
                font-size: 20px;
                font-weight: 600;
                color: #0F172A;
            }
            QLabel#SectionTitle {
                font-size: 14px;
                font-weight: 600;
                color: #1E293B;
            }
            QLabel#MutedText {
                color: #64748B;
            }
            QPushButton#PrimaryButton {
                background-color: #2563EB;
                color: #FFFFFF;
                border: none;
                border-radius: 6px;
                padding: 8px 18px;
                font-weight: 600;
            }
            QPushButton#PrimaryButton:hover {
                background-color: #1D4ED8;
            }
            QPushButton#PrimaryButton:disabled {
                background-color: #E2E8F0;
                color: #94A3B8;
            }
            QPushButton#DangerButton {
                background-color: #DC2626;
                color: #FFFFFF;
                border: none;
                border-radius: 6px;
                padding: 8px 18px;
                font-weight: 600;
            }
            QPushButton#DangerButton:hover {
                background-color: #B91C1C;
            }
            QPushButton#DangerButton:disabled {
                background-color: #E2E8F0;
                color: #94A3B8;
            }
            QPushButton#SecondaryButton {
                background-color: #FFFFFF;
                color: #0F172A;
                border: 1px solid #CBD5E1;
                border-radius: 6px;
                padding: 8px 16px;
            }
            QPushButton#SecondaryButton:hover {
                background-color: #F1F5F9;
            }
            QProgressBar {
                background-color: #E2E8F0;
                border: 1px solid #CBD5E1;
                border-radius: 4px;
                text-align: center;
                height: 20px;
                color: #0F172A;
            }
            QProgressBar::chunk {
                background-color: #2563EB;
                border-radius: 3px;
            }
            QTableWidget {
                background-color: #FFFFFF;
                alternate-background-color: #F8FAFC;
                border: 1px solid #E2E8F0;
                gridline-color: #E2E8F0;
                border-radius: 6px;
            }
            QHeaderView::section {
                background-color: #F1F5F9;
                color: #334155;
                padding: 6px 10px;
                border: none;
                border-bottom: 1px solid #E2E8F0;
                font-weight: 600;
            }
            QComboBox, QSpinBox, QLineEdit {
                background-color: #FFFFFF;
                border: 1px solid #CBD5E1;
                border-radius: 5px;
                padding: 5px 10px;
                color: #0F172A;
            }
        )";
    }
}

} // namespace

void ThemeManager::apply_theme(QApplication& app, AppTheme theme) {
    app.setStyle(QStyleFactory::create("Fusion"));

    bool use_dark = true;
    if (theme == AppTheme::Light) {
        use_dark = false;
    } else if (theme == AppTheme::System) {
        use_dark = (app.styleHints()->colorScheme() == Qt::ColorScheme::Dark);
    }

    QPalette palette;
    if (use_dark) {
        palette.setColor(QPalette::Window, QColor("#121417"));
        palette.setColor(QPalette::WindowText, QColor("#E6EAF0"));
        palette.setColor(QPalette::Base, QColor("#1A1D23"));
        palette.setColor(QPalette::AlternateBase, QColor("#1E2229"));
        palette.setColor(QPalette::Text, QColor("#E6EAF0"));
        palette.setColor(QPalette::Button, QColor("#22262E"));
        palette.setColor(QPalette::ButtonText, QColor("#E6EAF0"));
        palette.setColor(QPalette::Highlight, QColor("#2563EB"));
        palette.setColor(QPalette::HighlightedText, QColor("#FFFFFF"));
    } else {
        palette.setColor(QPalette::Window, QColor("#F8FAFC"));
        palette.setColor(QPalette::WindowText, QColor("#0F172A"));
        palette.setColor(QPalette::Base, QColor("#FFFFFF"));
        palette.setColor(QPalette::AlternateBase, QColor("#F8FAFC"));
        palette.setColor(QPalette::Text, QColor("#0F172A"));
        palette.setColor(QPalette::Button, QColor("#FFFFFF"));
        palette.setColor(QPalette::ButtonText, QColor("#0F172A"));
        palette.setColor(QPalette::Highlight, QColor("#2563EB"));
        palette.setColor(QPalette::HighlightedText, QColor("#FFFFFF"));
    }

    app.setPalette(palette);
    app.setStyleSheet(build_stylesheet(use_dark));
}

QString ThemeManager::theme_to_string(AppTheme theme) {
    switch (theme) {
        case AppTheme::Dark: return "Dark";
        case AppTheme::Light: return "Light";
        case AppTheme::System: return "System";
        default: return "Dark";
    }
}

AppTheme ThemeManager::string_to_theme(const QString& str) {
    if (str.compare("Light", Qt::CaseInsensitive) == 0) return AppTheme::Light;
    if (str.compare("System", Qt::CaseInsensitive) == 0) return AppTheme::System;
    return AppTheme::Dark;
}

} // namespace cpu_benchmark::ui::common
