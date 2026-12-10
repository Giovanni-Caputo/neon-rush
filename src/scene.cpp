#include "config.h"
#include "scene.h"

#include <GL/freeglut.h>
#include <GL/glu.h>

#include <algorithm>
#include <cmath>

namespace neon {
namespace {
void drawSky() {
    constexpr double z = -104.0;
    glBegin(GL_QUADS);
    glColor3f(0.23f, 0.035f, 0.25f);
    glVertex3d(-180, -50, z);
    glVertex3d(180, -50, z);
    glColor3f(0.025f, 0.016f, 0.095f);
    glVertex3d(180, 105, z);
    glVertex3d(-180, 105, z);
    glEnd();

    constexpr double radius = 14.0;
    constexpr double centerY = 15.0;
    glBegin(GL_QUADS);
    for (int band = -28; band < 28; ++band) {
        if (band < 2 && (band + 28) % 4 == 3) continue;
        const double bottom = band * 0.5;
        const double top = bottom + 0.5;
        const double lowerX = std::sqrt(radius * radius - bottom * bottom);
        const double upperX = std::sqrt(radius * radius - top * top);
        const float fade = static_cast<float>((bottom + radius) / (2.0 * radius));
        glColor3f(1.0f, 0.19f + 0.57f * fade, 0.56f - 0.30f * fade);
        glVertex3d(-lowerX, centerY + bottom, z + 1.0);
        glVertex3d(lowerX, centerY + bottom, z + 1.0);
        glVertex3d(upperX, centerY + top, z + 1.0);
        glVertex3d(-upperX, centerY + top, z + 1.0);
    }
    glEnd();
}

void drawTrack(double nearZ, double distance) {
    constexpr double halfWidth = trackWidth / 2;
    constexpr double lineY = groundY + 0.012;
    const double farZ = nearZ - 85.0;
    glColor3f(0.075f, 0.028f, 0.13f);
    glBegin(GL_QUADS);
    glVertex3d(-halfWidth, groundY, nearZ);
    glVertex3d(halfWidth, groundY, nearZ);
    glVertex3d(halfWidth, groundY, farZ);
    glVertex3d(-halfWidth, groundY, farZ);
    glEnd();

    glBegin(GL_LINES);
    glColor3f(0.32f, 0.10f, 0.48f);
    for (double side : {-1.0, 1.0}) {
        for (double x = halfWidth + 2.5; x < 30.0; x += 2.5) {
            glVertex3d(side * x, groundY, nearZ);
            glVertex3d(side * x, groundY, farZ);
        }
        for (double z = nearZ - 5.0 + std::fmod(distance, 5.0); z >= farZ; z -= 5.0) {
            glVertex3d(side * halfWidth, groundY, z);
            glVertex3d(side * 30.0, groundY, z);
        }
    }
    glColor3f(0.1f, 0.92f, 1.0f);
    for (double x : {-halfWidth, halfWidth}) {
        glVertex3d(x, lineY, nearZ);
        glVertex3d(x, lineY, farZ);
    }
    glColor3f(0.64f, 0.35f, 1.0f);
    for (double x : {-halfWidth / 3, halfWidth / 3}) {
        for (double z = nearZ + std::fmod(distance, 5.0); z > farZ; z -= 5.0) {
            if (z - 2.2 > nearZ) continue;
            glVertex3d(x, lineY, std::min(z, nearZ));
            glVertex3d(x, lineY, std::max(z - 2.2, farZ));
        }
    }
    glEnd();
}

void drawCity(double distance, bool lowDetail) {
    constexpr double spacing = 10.0;
    constexpr int blocks = 10;
    constexpr double cycle = spacing * blocks;
    const double progress = std::fmod(distance, cycle);
    for (int block = 0; block < blocks; ++block) {
        const double z = 12.0 - std::fmod(7.0 + block * spacing + cycle - progress, cycle);
        if (z > 6.0 || (lowDetail && z < -65.0)) continue;
        const double height = 4.0 + (block * 7 % 9);
        for (double x : {-9.0, 9.0}) {
            glPushMatrix();
            glTranslated(x, height / 2, z);
            glScaled(4.0, height, 5.0);
            glColor3f(0.035f, 0.055f, 0.14f);
            glutSolidCube(1.0);
            if (!lowDetail && z > -38.0) {
                glColor3f(0.44f, 0.13f, 0.62f);
                glutWireCube(1.002);
            }
            glPopMatrix();

            const double inner = x > 0.0 ? x - 2.01 : x + 2.01;
            glColor3f(0.10f, 0.77f, 0.92f);
            glBegin(GL_LINE_STRIP);
            glVertex3d(inner, 0.0, z + 2.51);
            glVertex3d(inner, height, z + 2.51);
            glVertex3d(x > 0.0 ? x + 2.0 : x - 2.0, height, z + 2.51);
            glEnd();
            if (lowDetail || z <= -38.0) continue;
            glColor3f(0.18f, 0.70f, 0.87f);
            glBegin(GL_LINES);
            for (double y = 1.0; y < height; y += 1.1) {
                glVertex3d(x - 1.4, y, z + 2.51);
                glVertex3d(x + 1.4, y, z + 2.51);
            }
            glEnd();
        }
    }
}

void drawCar(const Point3& position, bool boosting) {
    glPushMatrix();
    glTranslated(position.x, position.y, position.z);

    // Z negativo aponta para o nariz. A silhueta cabe na caixa de colisão.
    glBegin(GL_QUADS);
    if (boosting) glColor3f(1.0f, 0.73f, 0.15f);
    else glColor3f(0.21f, 0.11f, 0.38f);
    glVertex3d(-0.54, 0.20, -1.09);
    glVertex3d(0.54, 0.20, -1.09);
    glVertex3d(0.67, 0.46, 1.08);
    glVertex3d(-0.67, 0.46, 1.08);
    glVertex3d(-0.50, 0.10, -1.09);
    glVertex3d(0.50, 0.10, -1.09);
    glVertex3d(0.54, 0.20, -1.09);
    glVertex3d(-0.54, 0.20, -1.09);
    glColor3f(0.08f, 0.06f, 0.18f);
    glVertex3d(-0.60, 0.10, 1.08);
    glVertex3d(0.60, 0.10, 1.08);
    glVertex3d(0.67, 0.46, 1.08);
    glVertex3d(-0.67, 0.46, 1.08);
    for (double side : {-1.0, 1.0}) {
        glVertex3d(side * 0.5, 0.10, -1.09);
        glVertex3d(side * 0.6, 0.10, 1.08);
        glVertex3d(side * 0.67, 0.46, 1.08);
        glVertex3d(side * 0.54, 0.20, -1.09);
    }
    glColor3f(0.10f, 0.39f, 0.58f);
    glVertex3d(-0.42, 0.32, -0.51);
    glVertex3d(0.42, 0.32, -0.51);
    glVertex3d(0.31, 0.76, 0.17);
    glVertex3d(-0.31, 0.76, 0.17);
    glColor3f(0.12f, 0.08f, 0.27f);
    glVertex3d(-0.31, 0.76, 0.17);
    glVertex3d(0.31, 0.76, 0.17);
    glVertex3d(0.36, 0.42, 0.82);
    glVertex3d(-0.36, 0.42, 0.82);
    for (double side : {-1.0, 1.0}) {
        glVertex3d(side * 0.42, 0.32, -0.51);
        glVertex3d(side * 0.31, 0.76, 0.17);
        glVertex3d(side * 0.36, 0.42, 0.82);
        glVertex3d(side * 0.38, 0.30, -0.47);
    }
    glEnd();

    glColor3f(1.0f, 0.32f, 0.69f);
    glBegin(GL_LINE_LOOP);
    glVertex3d(-0.54, 0.207, -1.09);
    glVertex3d(0.54, 0.207, -1.09);
    glVertex3d(0.67, 0.467, 1.085);
    glVertex3d(-0.67, 0.467, 1.085);
    glEnd();

    glColor3f(1.0f, 0.18f, 0.53f);
    glBegin(GL_QUADS);
    glVertex3d(-0.52, 0.20, 1.11);
    glVertex3d(0.52, 0.20, 1.11);
    glVertex3d(0.52, 0.29, 1.11);
    glVertex3d(-0.52, 0.29, 1.11);
    glEnd();

    for (double x : {-0.49, 0.49}) {
        glPushMatrix();
        glTranslated(x, 0.23, 0.90);
        glScaled(0.32, 0.28, 0.48);
        glColor3f(0.10f, 0.83f, 1.0f);
        glutSolidCube(1.0);
        glPopMatrix();

        glColor3f(0.33f, 0.85f, 1.0f);
        glBegin(GL_TRIANGLES);
        glVertex3d(x - 0.12, 0.24, 1.15);
        glVertex3d(x + 0.12, 0.24, 1.15);
        glVertex3d(x, 0.24, boosting ? 2.25 : 1.43);
        if (position.y > groundY) {
            glVertex3d(x - 0.10, 0.14, 0.82);
            glVertex3d(x + 0.10, 0.14, 0.82);
            glVertex3d(x, std::max(-position.y, -0.75), 0.91);
        }
        glEnd();
    }
    glPopMatrix();
}

void drawObstacle(const Aabb& box) {
    glPushMatrix();
    glTranslated((box.min.x + box.max.x) / 2, (box.min.y + box.max.y) / 2,
                 (box.min.z + box.max.z) / 2);
    glScaled(box.max.x - box.min.x, box.max.y - box.min.y, box.max.z - box.min.z);
    const bool tall = box.max.y - box.min.y >= tallObstacleHeight;
    if (tall) glColor3f(0.40f, 0.10f, 0.65f);
    else glColor3f(0.65f, 0.06f, 0.20f);
    glutSolidCube(1.0);
    if (tall) glColor3f(0.82f, 0.53f, 1.0f);
    else glColor3f(1.0f, 0.37f, 0.30f);
    glutWireCube(1.005);
    glPopMatrix();
}

void drawLaneArrow(const Aabb& first, const Aabb& second) {
    const double occupiedX = (first.min.x + first.max.x + second.min.x + second.max.x) / 2;
    const double x = -occupiedX; // Os três centros somam zero.
    const double y = groundY + 0.025;
    const double tip = first.max.z + 4.0;
    glColor3f(0.17f, 1.0f, 0.66f);
    glBegin(GL_TRIANGLES);
    glVertex3d(x, y, tip);
    glVertex3d(x - 0.65, y, tip + 1.6);
    glVertex3d(x + 0.65, y, tip + 1.6);
    glEnd();
    glBegin(GL_QUADS);
    glVertex3d(x - 0.20, y, tip + 1.6);
    glVertex3d(x + 0.20, y, tip + 1.6);
    glVertex3d(x + 0.20, y, tip + 3.7);
    glVertex3d(x - 0.20, y, tip + 3.7);
    glEnd();
}
}

void resizeScene(int width, int height) {
    width = std::max(1, width);
    height = std::max(1, height);
    glViewport(0, 0, width, height);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(60.0, static_cast<double>(width) / height, 0.1, 120.0);
    glMatrixMode(GL_MODELVIEW);
}

void drawScene(const SceneView& scene) {
    glEnable(GL_DEPTH_TEST);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    gluLookAt(0.0, 4.0, 8.0, 0.0, 0.0, -12.0, 0.0, 1.0, 0.0);
    drawSky();
    drawCity(scene.distance, scene.lowDetail);
    for (const auto& segment : scene.segments) {
        drawTrack(segment.nearZ, scene.distance);
    }
    for (std::size_t index = 0; index < scene.obstacles.size(); ++index) {
        const auto& obstacle = scene.obstacles[index];
        drawObstacle(obstacle);
        if (index > 0 && scene.obstacles[index - 1].min.z == obstacle.min.z) {
            drawLaneArrow(scene.obstacles[index - 1], obstacle);
        }
    }
    if (scene.nitroPickup) {
        const auto& pickup = *scene.nitroPickup;
        glPushMatrix();
        glTranslated(pickup.x, pickup.y, pickup.z);
        glRotated(scene.distance * 6.0, 0.0, 1.0, 0.0);
        glScaled(0.38, 0.48, 0.38);
        glColor3f(0.15f, 0.93f, 1.0f);
        glutSolidOctahedron();
        glPopMatrix();
    }
    if (scene.coinPickup) {
        const auto& pickup = *scene.coinPickup;
        glPushMatrix();
        glTranslated(pickup.x, pickup.y, pickup.z);
        glRotated(scene.distance * 8.0, 0.0, 1.0, 0.0);
        glScaled(0.68, 0.68, 0.16);
        glColor3f(1.0f, 0.72f, 0.14f);
        glutSolidCylinder(0.5, 1.0, 10, 1);
        glPopMatrix();
    }
    drawCar(scene.playerPosition, scene.boosting && !scene.nitroWarning);
}
}
