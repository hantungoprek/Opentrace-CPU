#include "core/benchmark/benchmark_timer.hpp"

namespace cpu_benchmark::core::benchmark {

void BenchmarkTimer::start() {
    start_time_ = Clock::now();
    is_running_ = true;
}

void BenchmarkTimer::stop() {
    if (is_running_) {
        end_time_ = Clock::now();
        is_running_ = false;
    }
}

void BenchmarkTimer::reset() {
    start_time_ = TimePoint{};
    end_time_ = TimePoint{};
    is_running_ = false;
}

double BenchmarkTimer::elapsed_seconds() const {
    auto ns = elapsed_nanoseconds();
    return static_cast<double>(ns) / 1e9;
}

int64_t BenchmarkTimer::elapsed_nanoseconds() const {
    TimePoint current_end = is_running_ ? Clock::now() : end_time_;
    return std::chrono::duration_cast<std::chrono::nanoseconds>(current_end - start_time_).count();
}

int64_t BenchmarkTimer::elapsed_microseconds() const {
    TimePoint current_end = is_running_ ? Clock::now() : end_time_;
    return std::chrono::duration_cast<std::chrono::microseconds>(current_end - start_time_).count();
}

int64_t BenchmarkTimer::elapsed_milliseconds() const {
    TimePoint current_end = is_running_ ? Clock::now() : end_time_;
    return std::chrono::duration_cast<std::chrono::milliseconds>(current_end - start_time_).count();
}

} // namespace cpu_benchmark::core::benchmark
