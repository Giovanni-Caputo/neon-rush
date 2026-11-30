#include "game.h"

#include <cmath>

namespace neon {
GameState Game::state() const noexcept {
    return state_;
}

double Game::distance() const noexcept {
    return distance_;
}

bool Game::start() noexcept {
    if (state_ != GameState::Menu) {
        return false;
    }
    return restart();
}

bool Game::restart() noexcept {
    distance_ = 0.0;
    state_ = GameState::Playing;
    return true;
}

void Game::togglePause() noexcept {
    if (state_ == GameState::Playing) {
        state_ = GameState::Paused;
    } else if (state_ == GameState::Paused) {
        state_ = GameState::Playing;
    }
}

void Game::fatalCollision() noexcept {
    if (state_ == GameState::Playing) {
        state_ = GameState::GameOver;
    }
}

void Game::addDistance(double traveled) noexcept {
    if (state_ == GameState::Playing && traveled > 0.0 && std::isfinite(traveled)) {
        const double total = distance_ + traveled;
        if (std::isfinite(total)) {
            distance_ = total;
        }
    }
}

bool Game::returnToMenu() noexcept {
    if (state_ != GameState::GameOver) {
        return false;
    }
    state_ = GameState::Menu;
    distance_ = 0.0;
    return true;
}
}
