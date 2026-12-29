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

    constexpr double moonX = -15.0;
    constexpr double moonY = 20.0;
    constexpr double radius = 10.0;
    constexpr double moonZ = z + 1.0;
    glBegin(GL_TRIANGLE_FAN);
    glColor3f(0.75f, 0.85f, 0.98f);
    glVertex3d(moonX - 2.0, moonY + 1.0, moonZ);
    for (int i = 0; i <= 48; ++i) {
        const double angle = i * 6.283185307 / 48;
        const float light = static_cast<float>(0.56 - 0.36 * std::cos(angle));
        glColor3f(light * 0.83f, light * 0.93f, light);
        glVertex3d(moonX + radius * std::cos(angle), moonY + radius * std::sin(angle), moonZ);
    }
    glEnd();

    for (const auto& crater : {Point3{-4.1, 2.9, 1.8}, Point3{-1.2, -4.1, 2.35},
                               Point3{-5.7, -2.0, 1.0}, Point3{1.7, 4.1, 1.25}}) {
        glBegin(GL_TRIANGLE_FAN);
        glColor3f(0.26f, 0.34f, 0.54f);
        glVertex3d(moonX + crater.x, moonY + crater.y, moonZ + 0.1);
        glColor3f(0.44f, 0.52f, 0.72f);
        for (int i = 0; i <= 14; ++i) {
            const double angle = i * 6.283185307 / 14;
            glVertex3d(moonX + crater.x + crater.z * std::cos(angle),
                       moonY + crater.y + crater.z * std::sin(angle) * 0.65, moonZ + 0.1);
        }
        glEnd();
    }

    glBegin(GL_POINTS);
    for (int i = 0; i < 58; ++i) {
        const double x = (i * 47 % 219) - 109;
        const double y = 9 + (i * 17 % 61);
        if (std::hypot(x - moonX, y - moonY) < radius + 0.5) continue;
        const float tint = i % 3 == 0 ? 0.78f : 0.43f;
        glColor3f(tint * 0.75f, tint * 0.88f, tint);
        glVertex3d(x, y, z + 0.3);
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

void drawHotelSign(double x, double z, bool pinkSign) {
    glPushMatrix();
    glTranslated(x, 1.3, z);
    glColor3f(0.09f, 0.045f, 0.16f);
    glBegin(GL_QUADS);
    glVertex3d(-0.36, 0, 0); glVertex3d(0.36, 0, 0);
    glVertex3d(0.36, 2.55, 0); glVertex3d(-0.36, 2.55, 0);
    glEnd();
    if (pinkSign) glColor3f(1.0f, 0.37f, 0.78f);
    else glColor3f(0.30f, 0.91f, 1.0f);
    glBegin(GL_LINE_LOOP);
    glVertex3d(-0.36, 0, 0.01); glVertex3d(0.36, 0, 0.01);
    glVertex3d(0.36, 2.55, 0.01); glVertex3d(-0.36, 2.55, 0.01);
    glEnd();
    constexpr const char* label = "HOTEL";
    for (int i = 0; i < 5; ++i) {
        glPushMatrix();
        glTranslated(-0.145, 2.11 - i * 0.43, 0.02);
        glScaled(0.0028, 0.0032, 1);
        glutStrokeCharacter(GLUT_STROKE_MONO_ROMAN, label[i]);
        glPopMatrix();
    }
    glPopMatrix();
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
            if (z > -65 && block % 2 == 0) {
                drawHotelSign(x > 0.0 ? x - 1.4 : x + 1.4, z + 2.6, (block % 4 == 0) != (x > 0));
            }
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

void carPart(double x, double y, double z, double width, double height, double length) {
    glPushMatrix();
    glTranslated(x, y, z);
    glScaled(width, height, length);
    glutSolidCube(1.0);
    glPopMatrix();
}

void drawCar(const Point3& position, bool boosting) {
    glPushMatrix();
    glTranslated(position.x, position.y, position.z);

    // Chassi estreito entre dois módulos de roda, com a frente em Z negativo.
    const auto paint = [boosting] {
        if (boosting) glColor3f(1.0f, 0.73f, 0.15f);
        else glColor3f(0.16f, 0.18f, 0.27f);
    };
    paint();
    glBegin(GL_QUADS);
    glVertex3d(-0.34, 0.21, -1.09);
    glVertex3d(0.34, 0.21, -1.09);
    glVertex3d(0.46, 0.41, 0.82);
    glVertex3d(-0.46, 0.41, 0.82);
    glColor3f(0.045f, 0.055f, 0.10f);
    glVertex3d(-0.46, 0.41, 0.82);
    glVertex3d(0.46, 0.41, 0.82);
    glVertex3d(0.40, 0.12, 0.82);
    glVertex3d(-0.40, 0.12, 0.82);
    glEnd();

    glColor3f(0.08f, 0.28f, 0.42f);
    glBegin(GL_QUADS);
    glVertex3d(-0.35, 0.29, -0.61);
    glVertex3d(0.35, 0.29, -0.61);
    glVertex3d(0.29, 0.75, 0.04);
    glVertex3d(-0.29, 0.75, 0.04);
    glColor3f(0.12f, 0.16f, 0.28f);
    glVertex3d(-0.29, 0.75, 0.04);
    glVertex3d(0.29, 0.75, 0.04);
    glVertex3d(0.37, 0.40, 0.65);
    glVertex3d(-0.37, 0.40, 0.65);
    glEnd();

    for (double x : {-0.49, 0.49}) {
        paint();
        carPart(x, 0.35, 0.38, 0.34, 0.25, 1.22);
        for (double z : {-0.66, 0.72}) {
            glPushMatrix();
            glTranslated(x - 0.13, 0.23, z);
            glRotated(90, 0, 1, 0);
            glColor3f(0.035f, 0.045f, 0.09f);
            glutSolidCylinder(0.23, 0.30, 10, 1);
            glPopMatrix();
        }
        glColor3f(0.07f, 0.88f, 0.98f);
        carPart(x, 0.40, 1.002, 0.26, 0.035, 0.015);
        paint();
        carPart(x, 0.56, 0.86, 0.08, 0.25, 0.12);

        glColor3f(0.28f, 0.82f, 1.0f);
        glBegin(GL_TRIANGLES);
        glVertex3d(x - 0.10, 0.27, 1.00);
        glVertex3d(x + 0.10, 0.27, 1.00);
        glVertex3d(x, 0.25, boosting ? 2.25 : 1.27);
        if (position.y > groundY) {
            glVertex3d(x - 0.09, 0.15, 0.64);
            glVertex3d(x + 0.09, 0.15, 0.64);
            glVertex3d(x, std::max(-position.y, -0.70), 0.75);
        }
        glEnd();
    }

    paint();
    carPart(0.0, 0.70, 0.88, 1.32, 0.07, 0.26);
    glColor3f(1.0f, 0.24f, 0.60f);
    carPart(0.0, 0.70, 1.018, 1.17, 0.025, 0.018);
    glColor3f(0.11f, 0.86f, 0.99f);
    carPart(0.0, 0.48, 0.66, 0.52, 0.024, 0.021);
    glPopMatrix();
}

void drawObstacle(const Aabb& box) {
    glPushMatrix();
    glTranslated((box.min.x + box.max.x) / 2, (box.min.y + box.max.y) / 2,
                 (box.min.z + box.max.z) / 2);
    glScaled(box.max.x - box.min.x, box.max.y - box.min.y, box.max.z - box.min.z);
    const bool tall = box.max.y - box.min.y >= tallObstacleHeight;
    const bool jumpBarrier = box.max.x - box.min.x >= trackWidth;
    if (jumpBarrier) glColor3f(0.40f, 0.22f, 0.04f);
    else if (tall) glColor3f(0.40f, 0.10f, 0.65f);
    else glColor3f(0.65f, 0.06f, 0.20f);
    glutSolidCube(1.0);
    if (jumpBarrier) glColor3f(1.0f, 0.73f, 0.24f);
    else if (tall) glColor3f(0.82f, 0.53f, 1.0f);
    else glColor3f(1.0f, 0.37f, 0.30f);
    glutWireCube(1.005);
    if (jumpBarrier) {
        glBegin(GL_LINES);
        for (double x = -0.45; x < 0.45; x += 0.10) {
            glVertex3d(x, -0.29, 0.504); glVertex3d(x + 0.045, 0, 0.504);
            glVertex3d(x + 0.045, 0, 0.504); glVertex3d(x, 0.29, 0.504);
        }
        glEnd();
    } else if (!tall) {
        glBegin(GL_QUADS);
        for (double y : {-0.27, -0.04, 0.19}) {
            glVertex3d(-0.36, y, 0.504); glVertex3d(0.36, y, 0.504);
            glVertex3d(0.32, y + 0.065, 0.504); glVertex3d(-0.40, y + 0.065, 0.504);
        }
        glEnd();
    }
    glPopMatrix();
}

void drawLaneArrow(const Aabb& first, const Aabb& second) {
    const double occupiedX = (first.min.x + first.max.x + second.min.x + second.max.x) / 2;
    const double x = -occupiedX; // Os três centros somam zero.
    const double y = groundY + 0.025;
    const double tip = first.max.z + 4.0;
    glColor3f(0.30f, 0.07f, 0.40f);
    glBegin(GL_QUADS);
    glVertex3d(x - 0.9, y - 0.003, tip - 0.6);
    glVertex3d(x + 0.9, y - 0.003, tip - 0.6);
    glVertex3d(x + 0.9, y - 0.003, tip + 4.3);
    glVertex3d(x - 0.9, y - 0.003, tip + 4.3);
    glEnd();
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
