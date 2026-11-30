#pragma once

#include <algorithm>
#include <chrono>

namespace neon {
// O loop chama tick a cada quadro, inclusive enquanto o jogo estiver pausado.
class FrameClock {
public:
    using Clock = std::chrono::steady_clock;

    void reset(Clock::time_point now = Clock::now()) noexcept {
        previous_ = now;
    }

    double tick(Clock::time_point now = Clock::now()) noexcept {
        const std::chrono::duration<double> elapsed = now - previous_;
        previous_ = now;
        return std::clamp(elapsed.count(), 0.0, 0.05);
    }

private:
    Clock::time_point previous_ = Clock::now();
};
}
