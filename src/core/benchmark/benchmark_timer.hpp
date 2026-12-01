#pragma once

#include <chrono>
#include <cstdint>

namespace cpu_benchmark::core::benchmark {

class BenchmarkTimer {
public:
    using Clock = std::chrono::steady_clock;
    using TimePoint = Clock::time_point;
    using Duration = Clock::duration;

    BenchmarkTimer() = default;

    void start();
    void stop();
    void reset();

    [[nodiscard]] bool is_running() const noexcept { return is_running_; }
    [[nodiscard]] double elapsed_seconds() const;
    [[nodiscard]] int64_t elapsed_nanoseconds() const;
    [[nodiscard]] int64_t elapsed_microseconds() const;
    [[nodiscard]] int64_t elapsed_milliseconds() const;

private:
    TimePoint start_time_{};
    TimePoint end_time_{};
    bool is_running_{false};
};

} // namespace cpu_benchmark::core::benchmark
