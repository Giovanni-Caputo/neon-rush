#include "obstacles.h"

#include "config.h"

#include <algorithm>
#include <cmath>

namespace neon {
Obstacles::Obstacles(unsigned seed) {
    reset(seed);
}

void Obstacles::reset(unsigned seed) {
    random_.seed(seed);
    boxes_.clear();
    rowPattern_ = 0;
    openingPattern_ = 0;
    boxes_.push_back({{-obstacleHalfWidth, groundY, spawnZ - obstacleHalfDepth},
                      {obstacleHalfWidth, groundY + obstacleHeight, spawnZ + obstacleHalfDepth}});
}

const std::vector<Aabb>& Obstacles::boxes() const noexcept {
    return boxes_;
}

bool Obstacles::advance(double distance, const Aabb& player, const Point3& playerMovement,
                        bool invulnerable) {
    if (!std::isfinite(distance) || distance < 0.0 || distance > obstacleSpacing) {
        return false;
    }
    for (const auto& box : boxes_) {
        if (!invulnerable && overlapsDuringStep(player, playerMovement, box, {0.0, 0.0, distance})) {
            return true;
        }
    }
    for (auto& box : boxes_) {
        box.min.z += distance;
        box.max.z += distance;
    }

    const double lastCenterZ = boxes_.back().min.z + obstacleHalfDepth;
    if (lastCenterZ >= spawnZ + obstacleSpacing) {
        spawn(lastCenterZ - obstacleSpacing);
    }
    boxes_.erase(std::remove_if(boxes_.begin(), boxes_.end(), [](const Aabb& box) {
        return box.min.z > obstacleCullZ;
    }), boxes_.end());
    return false;
}

void Obstacles::spawn(double centerZ) {
    enum class Row { Low, Tall, Mixed, DoubleTall, DoubleLow, Overhead };
    constexpr std::array pattern{Row::Low, Row::Overhead, Row::Tall, Row::Low, Row::Mixed,
                                 Row::DoubleTall, Row::Low, Row::DoubleLow, Row::Overhead, Row::Low};
    constexpr std::array<std::size_t, 4> openings{1, 2, 1, 0};
    const Row row = pattern[rowPattern_];
    const auto addWall = [&](double x, double height) {
        boxes_.push_back({
            {x - obstacleHalfWidth, groundY, centerZ - obstacleHalfDepth},
            {x + obstacleHalfWidth, groundY + height, centerZ + obstacleHalfDepth}
        });
    };
    if (row == Row::Overhead) {
        boxes_.push_back({
            {-trackWidth / 2, overheadBarrierClearance, centerZ - obstacleHalfDepth},
            {trackWidth / 2, tallObstacleHeight, centerZ + obstacleHalfDepth}
        });
    } else if (row == Row::Mixed || row == Row::DoubleTall || row == Row::DoubleLow) {
        bool secondWall = false;
        for (std::size_t index = 0; index < laneCenters.size(); ++index) {
            if (index == openings[openingPattern_]) continue;
            const bool tall = row == Row::DoubleTall || (row == Row::Mixed && secondWall);
            addWall(laneCenters[index], tall ? tallObstacleHeight : obstacleHeight);
            secondWall = true;
        }
        openingPattern_ = (openingPattern_ + 1) % openings.size();
    } else {
        std::uniform_int_distribution<std::size_t> lane(0, laneCenters.size() - 1);
        addWall(laneCenters[lane(random_)], row == Row::Tall ? tallObstacleHeight : obstacleHeight);
    }
    rowPattern_ = (rowPattern_ + 1) % pattern.size();
}
}
