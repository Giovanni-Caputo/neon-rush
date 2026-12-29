#pragma once

#include "game.h"

#include <cstdint>

namespace neon {
struct HudView {
    GameState state;
    std::uint64_t points;
    std::uint64_t lastPoints;
    std::uint64_t record;
    std::uint64_t distance;
    int coins;
    int level;
    int charge;
    int selection;
    int nitroSeconds;
    int activeSeconds;
    bool music;
    bool newRecord;
    bool nitroBonus;
};

void drawHud(const HudView& view);
}
