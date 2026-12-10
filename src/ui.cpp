#include "ui.h"

#include <cmath>
#include <iomanip>
#include <locale>
#include <sstream>

namespace neon {
MenuResult handleMenuAction(Game& game, MenuAction action) noexcept {
    switch (action) {
    case MenuAction::Start:
        return {game.start(), false};
    case MenuAction::TogglePause:
        game.togglePause();
        return {};
    case MenuAction::Restart:
        return {game.restart(), false};
    case MenuAction::Exit:
        return {false, true};
    case MenuAction::ReturnToMenu:
        return {game.returnToMenu(), false};
    }
    return {};
}

MenuView menuView(const Game& game) {
    std::ostringstream score;
    score.imbue(std::locale::classic());
    score << "Distancia " << std::fixed << std::setprecision(0) << std::floor(game.distance()) << " m";

    switch (game.state()) {
    case GameState::Menu:
        return {"NEON RUSH", "Enter para iniciar | A/D ou setas para mover | Esc para sair", {}};
    case GameState::Playing:
        return {{}, {}, score.str()};
    case GameState::Paused:
        return {"PAUSA", "P para continuar | R para reiniciar | Esc para sair", score.str()};
    case GameState::GameOver:
        return {"GAME OVER", "R para reiniciar | M para voltar ao menu | Esc para sair", score.str()};
    }
    return {};
}
}
