#pragma once

#include "game.h"

#include <string>
#include <string_view>

namespace neon {
enum class MenuAction { Start, TogglePause, Restart, Exit, ReturnToMenu };

struct MenuResult {
    bool resetWorld = false;
    bool exitRequested = false;
};

struct MenuView {
    std::string_view title;
    std::string_view instructions;
    std::string score;
};

MenuResult handleMenuAction(Game& game, MenuAction action) noexcept;
MenuView menuView(const Game& game);
}
