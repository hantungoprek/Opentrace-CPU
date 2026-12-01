#pragma once

#include <QObject>
#include <QThread>
#include <atomic>
#include <chrono>
#include "core/benchmark/benchmark_config.hpp"
#include "core/benchmark/benchmark_result.hpp"
#include "core/benchmark/benchmark_state.hpp"
#include "core/threading/cancellation_token.hpp"

Q_DECLARE_METATYPE(cpu_benchmark::core::benchmark::ProgressUpdate)
Q_DECLARE_METATYPE(cpu_benchmark::core::benchmark::BenchmarkSessionResult)

namespace cpu_benchmark::ui::common {

class BenchmarkWorker : public QObject {
    Q_OBJECT

public:
    explicit BenchmarkWorker(QObject* parent = nullptr);
    ~BenchmarkWorker() override;

    void start_benchmark(const core::benchmark::BenchmarkConfig& config);
    void request_cancel();
    [[nodiscard]] bool is_running() const noexcept { return running_.load(); }

signals:
    void progress_updated(const cpu_benchmark::core::benchmark::ProgressUpdate& update);
    void benchmark_finished(const cpu_benchmark::core::benchmark::BenchmarkSessionResult& result);

private:
    std::atomic<bool> running_{false};
    core::threading::CancellationToken cancellation_token_;
    QThread* worker_thread_{nullptr};
};

} // namespace cpu_benchmark::ui::common
