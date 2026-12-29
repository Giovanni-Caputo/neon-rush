#pragma once

#include <array>

namespace neon {
inline constexpr std::array<double, 3> laneCenters{-3.0, 0.0, 3.0};
inline constexpr int initialLane = 1;
inline constexpr double trackWidth = 9.0;
inline constexpr double groundY = 0.0;
inline constexpr double playerZ = 0.0;
inline constexpr double spawnZ = -80.0;
inline constexpr double obstacleSpacing = 24.0;
inline constexpr double obstacleHalfWidth = 0.9;
inline constexpr double obstacleHalfDepth = 0.65;
inline constexpr double obstacleHeight = 1.5;
inline constexpr double tallObstacleHeight = 3.8;
inline constexpr double overheadBarrierClearance = 1.3;
inline constexpr double obstacleCullZ = 10.0;
inline constexpr int metersPerLevel = 1000;
inline constexpr int coinsPerNitroSecond = 25;
inline constexpr int baseNitroSeconds = 4;
}
