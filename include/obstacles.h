#pragma once

#include "collision.h"

#include <random>
#include <vector>

namespace neon {
class Obstacles {
public:
    explicit Obstacles(unsigned seed);
    void reset(unsigned seed);

    const std::vector<Aabb>& boxes() const noexcept;

    // Use a caixa do jogador no início do passo e distância entre 0 e obstacleSpacing.
    // Distâncias fora desse intervalo são ignoradas. Retorna true se houve contato.
    // Em caso de colisão, as caixas permanecem nas poses do início do passo.
    bool advance(double distance, const Aabb& player, const Point3& playerMovement,
                 bool invulnerable = false);

private:
    void spawn(double centerZ);

    std::mt19937 random_;
    std::vector<Aabb> boxes_;
    unsigned rowPattern_ = 0;
    std::size_t openingPattern_ = 0;
};
}
