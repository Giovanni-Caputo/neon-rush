#pragma once

#include "collision.h"

#include <optional>
#include <vector>

namespace neon {
struct TrackSegment {
    double nearZ; // Extremo mais próximo do jogador ao gerar o segmento.
};

struct SceneView {
    Point3 playerPosition;
    const std::vector<TrackSegment>& segments;
    const std::vector<Aabb>& obstacles;
    double distance = 0.0;
    bool boosting = false;
    std::optional<Point3> nitroPickup;
    std::optional<Point3> coinPickup;
    bool nitroWarning = false;
    bool lowDetail = false;
};

// Pontos de integração a implementar pelo grupo após criar o contexto OpenGL.
void resizeScene(int width, int height);
void drawScene(const SceneView& scene);
}
