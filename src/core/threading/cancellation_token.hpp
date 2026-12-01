#pragma once

#include <atomic>

namespace cpu_benchmark::core::threading {

class CancellationToken {
public:
    CancellationToken() : cancelled_(false) {}

    void request_cancel() noexcept {
        cancelled_.store(true, std::memory_order_release);
    }

    [[nodiscard]] bool is_cancelled() const noexcept {
        return cancelled_.load(std::memory_order_acquire);
    }

    void reset() noexcept {
        cancelled_.store(false, std::memory_order_release);
    }

private:
    std::atomic<bool> cancelled_{false};
};

} // namespace cpu_benchmark::core::threading
