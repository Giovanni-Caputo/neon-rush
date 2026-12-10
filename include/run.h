#pragma once

#include "obstacles.h"
#include "ui.h"

namespace neon {
class Run {
public:
    explicit Run(unsigned seed);

    const Game& game() const noexcept;
    const std::vector<Aabb>& obstacleBoxes() const noexcept;
    MenuResult handleAction(MenuAction action);

    // true confirma o passo: o chamador pode aplicar a pose e mover a pista.
    bool step(double distance, const Aabb& player, const Point3& playerMovement,
              bool invulnerable = false);

private:
    unsigned seed_;
    Game game_;
    Obstacles obstacles_;
};
}
