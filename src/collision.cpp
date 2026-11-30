#include "collision.h"

#include <algorithm>

namespace neon {
bool overlaps(const Aabb& first, const Aabb& second) noexcept {
    return first.min.x <= second.max.x && second.min.x <= first.max.x
        && first.min.y <= second.max.y && second.min.y <= first.max.y
        && first.min.z <= second.max.z && second.min.z <= first.max.z;
}

namespace {
bool intersectTimeWindow(double firstMin, double firstMax,
                         double secondMin, double secondMax, double movement,
                         double& entry, double& exit) noexcept {
    if (movement == 0.0) {
        return firstMin <= secondMax && secondMin <= firstMax;
    }
    const double nearTime = (secondMin - firstMax) / movement;
    const double farTime = (secondMax - firstMin) / movement;
    entry = std::max(entry, std::min(nearTime, farTime));
    exit = std::min(exit, std::max(nearTime, farTime));
    return entry <= exit;
}
}

bool overlapsDuringStep(const Aabb& first, const Point3& firstMovement,
                        const Aabb& second, const Point3& secondMovement) noexcept {
    double entry = 0.0;
    double exit = 1.0;
    return intersectTimeWindow(first.min.x, first.max.x, second.min.x, second.max.x,
                               firstMovement.x - secondMovement.x, entry, exit)
        && intersectTimeWindow(first.min.y, first.max.y, second.min.y, second.max.y,
                               firstMovement.y - secondMovement.y, entry, exit)
        && intersectTimeWindow(first.min.z, first.max.z, second.min.z, second.max.z,
                               firstMovement.z - secondMovement.z, entry, exit);
}
}
