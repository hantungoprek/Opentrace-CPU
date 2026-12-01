#pragma once

#include <QWidget>

namespace cpu_benchmark::ui::about {

class AboutWidget : public QWidget {
    Q_OBJECT

public:
    explicit AboutWidget(QWidget* parent = nullptr);
};

} // namespace cpu_benchmark::ui::about
