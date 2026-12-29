#pragma once

#include "config.h"

#include <algorithm>
#include <cmath>
#include <cstdint>

namespace neon {
inline int levelAt(double distance) noexcept {
    return 1 + static_cast<int>(distance / metersPerLevel);
}

inline double speedAt(double distance) noexcept {
    const double approach = std::clamp((distance - 80.0) / 520.0, 0.0, 1.0);
    const double beyond = std::max(0.0, distance - 600.0) / 4000.0;
    return 14.0 + 17.0 * approach + 6.0 * std::log1p(std::log1p(beyond));
}

inline int nitroDurationFor(int coins) noexcept {
    return baseNitroSeconds + coins / coinsPerNitroSecond;
}

inline std::uint64_t racePoints(double distance, int coins) noexcept {
    return static_cast<std::uint64_t>(distance) + 100ULL * coins;
}
}
