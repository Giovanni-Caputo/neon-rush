#include "config.h"
#include "scene.h"

#include <GL/freeglut.h>
#include <GL/glu.h>

#include <algorithm>
#include <cmath>

namespace neon {
namespace {
void drawTrack(double nearZ, double distance) {
    constexpr double halfWidth = trackWidth / 2;
    constexpr double lineY = groundY + 0.012;
    const double farZ = nearZ - 85.0;
    glColor3f(0.07f, 0.09f, 0.18f);
    glBegin(GL_QUADS);
    glVertex3d(-halfWidth, groundY, nearZ);
    glVertex3d(halfWidth, groundY, nearZ);
    glVertex3d(halfWidth, groundY, farZ);
    glVertex3d(-halfWidth, groundY, farZ);
    glEnd();

    glBegin(GL_LINES);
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
            glColor3f(0.10f, 0.08f, 0.22f);
            glutSolidCube(1.0);
            if (!lowDetail && z > -38.0) {
                glColor3f(0.44f, 0.13f, 0.62f);
                glutWireCube(1.002);
            }
            glPopMatrix();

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

    if (boosting) glColor3f(1.0f, 0.73f, 0.15f);
    else glColor3f(0.16f, 0.22f, 0.34f);
    glPushMatrix();
    glTranslated(0.0, 0.27, 0.0);
    glScaled(1.35, 0.42, 2.2);
    glutSolidCube(1.0);
    glPopMatrix();

    glColor3f(0.43f, 0.18f, 0.78f);
    glPushMatrix();
    glTranslated(0.0, 0.62, 0.15);
    glScaled(0.85, 0.34, 0.98);
    glutSolidCube(1.0);
    glPopMatrix();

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
