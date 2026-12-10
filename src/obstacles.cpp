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
    openLane_ = initialLane;
    spawn(spawnZ);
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
    const double height = rowPattern_ == 2 || rowPattern_ == 5
        ? tallObstacleHeight : obstacleHeight;
    const auto addWall = [&](double x) {
        boxes_.push_back({
            {x - obstacleHalfWidth, groundY, centerZ - obstacleHalfDepth},
            {x + obstacleHalfWidth, groundY + height, centerZ + obstacleHalfDepth}
        });
    };
    if (rowPattern_ == 3 || rowPattern_ == 5) {
        for (std::size_t index = 0; index < laneCenters.size(); ++index) {
            if (index != openLane_) addWall(laneCenters[index]);
        }
        openLane_ = (openLane_ + 1) % laneCenters.size();
    } else {
        std::uniform_int_distribution<std::size_t> lane(0, laneCenters.size() - 1);
        addWall(laneCenters[lane(random_)]);
    }
    rowPattern_ = (rowPattern_ + 1) % 8;
}
}
