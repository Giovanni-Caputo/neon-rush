#pragma once

#include <array>

namespace neon {
inline constexpr std::array<double, 3> laneCenters{-3.0, 0.0, 3.0};
inline constexpr int initialLane = 1;
inline constexpr double trackWidth = 9.0;
inline constexpr double groundY = 0.0;
inline constexpr double playerZ = 0.0;
inline constexpr double spawnZ = -80.0;
}
