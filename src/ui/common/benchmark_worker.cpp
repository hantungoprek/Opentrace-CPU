#include "ui/common/benchmark_worker.hpp"

#include "core/benchmark/benchmark_runner.hpp"

namespace cpu_benchmark::ui::common {

BenchmarkWorker::BenchmarkWorker(QObject* parent)
    : QObject(parent) {
    qRegisterMetaType<core::benchmark::ProgressUpdate>("cpu_benchmark::core::benchmark::ProgressUpdate");
    qRegisterMetaType<core::benchmark::BenchmarkSessionResult>("cpu_benchmark::core::benchmark::BenchmarkSessionResult");
}

BenchmarkWorker::~BenchmarkWorker() {
    request_cancel();
    if (worker_thread_) {
        worker_thread_->quit();
        worker_thread_->wait();
        delete worker_thread_;
        worker_thread_ = nullptr;
    }
}

void BenchmarkWorker::start_benchmark(const core::benchmark::BenchmarkConfig& config) {
    if (running_.load()) {
        return;
    }

    if (worker_thread_) {
        worker_thread_->quit();
        worker_thread_->wait();
        delete worker_thread_;
        worker_thread_ = nullptr;
    }

    cancellation_token_.reset();
    running_.store(true);

    worker_thread_ = QThread::create([this, config]() {
        core::benchmark::BenchmarkRunner runner(config);
        auto last_emit = std::chrono::steady_clock::now() - std::chrono::milliseconds(200);

        auto result = runner.run_session(cancellation_token_, [this, &last_emit](const core::benchmark::ProgressUpdate& update) {
            auto now = std::chrono::steady_clock::now();
            bool is_terminal_or_transition =
                (update.state != core::benchmark::BenchmarkState::Running) ||
                (now - last_emit >= std::chrono::milliseconds(150));

            if (is_terminal_or_transition) {
                last_emit = now;
                emit progress_updated(update);
            }
        });

        running_.store(false);
        emit benchmark_finished(result);
    });

    worker_thread_->start();
}

void BenchmarkWorker::request_cancel() {
    cancellation_token_.request_cancel();
}

} // namespace cpu_benchmark::ui::common
