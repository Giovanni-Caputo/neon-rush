#include "run.h"

#include "config.h"

#include <cmath>

namespace neon {
Run::Run(unsigned seed) : seed_(seed), obstacles_(seed) {}

const Game& Run::game() const noexcept {
    return game_;
}

const std::vector<Aabb>& Run::obstacleBoxes() const noexcept {
    return obstacles_.boxes();
}

MenuResult Run::handleAction(MenuAction action) {
    const auto result = handleMenuAction(game_, action);
    if (result.resetWorld) {
        obstacles_.reset(seed_);
    }
    return result;
}

bool Run::step(double distance, const Aabb& player, const Point3& playerMovement,
               bool invulnerable) {
    if (game_.state() != GameState::Playing || !std::isfinite(distance)
        || distance < 0.0 || distance > obstacleSpacing) {
        return false;
    }
    if (obstacles_.advance(distance, player, playerMovement, invulnerable)) {
        game_.fatalCollision();
        return false;
    }
    game_.addDistance(distance);
    return true;
}
}
