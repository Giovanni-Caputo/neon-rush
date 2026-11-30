#pragma once

namespace neon {
enum class GameState { Menu, Playing, Paused, GameOver };

class Game {
public:
    GameState state() const noexcept;
    double distance() const noexcept;

    // true indica que a integração deve restaurar jogador, pista e obstáculos.
    bool start() noexcept;
    bool restart() noexcept;
    void togglePause() noexcept;
    void fatalCollision() noexcept;
    bool returnToMenu() noexcept;
    void addDistance(double traveled) noexcept;

private:
    GameState state_ = GameState::Menu;
    double distance_ = 0.0;
};
}
