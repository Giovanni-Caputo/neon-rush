#pragma once

namespace neon {
struct Point3 {
    double x;
    double y;
    double z;
};

struct Aabb {
    Point3 min;
    Point3 max;
};

// Os limites devem ser finitos e ordenados. Contato conta como colisão.
bool overlaps(const Aabb& first, const Aabb& second) noexcept;

// Deslocamentos totais no mesmo subpasso, com caixas de tamanho constante.
bool overlapsDuringStep(const Aabb& first, const Point3& firstMovement,
                        const Aabb& second, const Point3& secondMovement) noexcept;
}
