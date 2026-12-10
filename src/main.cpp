#include "config.h"
#include "frame_clock.h"
#include "run.h"
#include "scene.h"

#include <GL/freeglut.h>

#include <algorithm>

namespace {
const std::vector<neon::TrackSegment> segments{{5.0}};
neon::Run run(42);
neon::FrameClock clock;
int lane = neon::initialLane;
double liftSpeed = 0.0;
double boostTime = 0.0;
bool nitroReady = false;
double pickupAt = 188.0;
int pickupLane = 0;
bool showTiming = false;
using Clock = neon::FrameClock::Clock;
Clock::time_point lastFrame{};
double frameMs = 0.0;
double drawMs = 0.0;
neon::SceneView scene{{neon::laneCenters[neon::initialLane], neon::groundY, neon::playerZ},
                      segments, run.obstacleBoxes(), 0.0, false, std::nullopt, false};

void updatePickup() {
    const double z = scene.distance - pickupAt;
    if (z >= neon::spawnZ) {
        scene.nitroPickup = neon::Point3{neon::laneCenters[pickupLane], 0.55, z};
    } else {
        scene.nitroPickup.reset();
    }
}

int difficultyLevel() {
    return 1 + static_cast<int>(std::min(5.0, run.game().distance() / 90.0));
}

void drawHud() {
    const int height = glutGet(GLUT_WINDOW_HEIGHT);
    const auto view = neon::menuView(run.game());
    glDisable(GL_DEPTH_TEST);
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    glOrtho(0, glutGet(GLUT_WINDOW_WIDTH), 0, height, -1, 1);
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();
    glColor3f(0.88f, 0.97f, 1.0f);
    const auto print = [](int y, std::string_view text) {
        glRasterPos2i(20, y);
        for (unsigned char character : text) {
            glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, character);
        }
    };
    print(height - 28, view.title.empty() ? std::string_view(view.score) : view.title);
    if (!view.title.empty()) {
        print(height - 54, view.score);
        print(height - 80, view.instructions);
    }
    print(height - 108, "Espaco: jato | B: nitro");
    print(height - 134, scene.boosting ? "NITRO ATIVO" :
                         nitroReady ? "NITRO PRONTO" : "NITRO VAZIO");
    print(height - 160, "Nivel " + std::to_string(difficultyLevel()));
    if (showTiming) {
        print(height - 186, "Quadro " + std::to_string(static_cast<int>(frameMs)) +
              " ms | desenho + troca " + std::to_string(static_cast<int>(drawMs)) + " ms");
        print(height - 212, scene.lowDetail ? "F4: detalhe reduzido" : "F4: detalhe normal");
    }
    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
    glEnable(GL_DEPTH_TEST);
}

void display() {
    const auto now = Clock::now();
    if (lastFrame != Clock::time_point{}) {
        frameMs = std::chrono::duration<double, std::milli>(now - lastFrame).count();
    }
    lastFrame = now;
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    neon::drawScene(scene);
    drawHud();
    glutSwapBuffers();
    drawMs = std::chrono::duration<double, std::milli>(Clock::now() - now).count();
}

void moveLane(int change) {
    if (run.game().state() != neon::GameState::Playing) return;
    lane = std::clamp(lane + change, 0, static_cast<int>(neon::laneCenters.size()) - 1);
}

void action(neon::MenuAction command) {
    if (run.handleAction(command).resetWorld) {
        lane = neon::initialLane;
        scene.playerPosition.x = neon::laneCenters[lane];
        scene.playerPosition.y = neon::groundY;
        scene.distance = 0.0;
        scene.boosting = false;
        liftSpeed = 0.0;
        boostTime = 0.0;
        nitroReady = false;
        pickupAt = 188.0;
        pickupLane = 0;
        updatePickup();
    }
    clock.reset();
    glutPostRedisplay();
}

void keyboard(unsigned char key, int, int) {
    if (key == 27) glutLeaveMainLoop();
    if (key == 'a' || key == 'A') moveLane(-1);
    if (key == 'd' || key == 'D') moveLane(1);
    if (key == '\r' || key == '\n') action(neon::MenuAction::Start);
    if (key == 'p' || key == 'P') action(neon::MenuAction::TogglePause);
    if (key == 'r' || key == 'R') action(neon::MenuAction::Restart);
    if (key == 'm' || key == 'M') action(neon::MenuAction::ReturnToMenu);
    if (run.game().state() != neon::GameState::Playing) return;
    if (key == ' ' && scene.playerPosition.y == neon::groundY && liftSpeed == 0.0) {
        liftSpeed = 10.0;
    }
    if ((key == 'b' || key == 'B') && nitroReady && boostTime == 0.0) {
        nitroReady = false;
        boostTime = 3.0;
        scene.boosting = true;
    }
}

void arrows(int key, int, int) {
    if (key == GLUT_KEY_LEFT) moveLane(-1);
    if (key == GLUT_KEY_RIGHT) moveLane(1);
    if (key == GLUT_KEY_F3) showTiming = !showTiming;
    if (key == GLUT_KEY_F4) scene.lowDetail = !scene.lowDetail;
    glutPostRedisplay();
}

void update(int) {
    const double dt = clock.tick();
    if (dt > 0.0 && run.game().state() == neon::GameState::Playing) {
        const auto& position = scene.playerPosition;
        const double move = std::clamp(neon::laneCenters[lane] - position.x,
                                       -12.0 * dt, 12.0 * dt);
        const neon::Aabb player{{position.x - 0.675, position.y + 0.06, position.z - 1.1},
                                {position.x + 0.675, position.y + 0.79, position.z + 1.1}};
        constexpr double gravity = 20.0;
        const double nextY = std::max(neon::groundY, position.y + liftSpeed * dt
                                                       - 0.5 * gravity * dt * dt);
        const double boostStep = std::min(dt, boostTime);
        const double speed = 16.0 + 3.0 * (difficultyLevel() - 1);
        const double traveled = speed * dt + 7.0 * boostStep;
        const neon::Point3 playerMovement{move, nextY - position.y, 0.0};
        if (run.step(traveled, player, playerMovement, boostTime > 0.0)) {
            if (scene.nitroPickup) {
                const auto& pickup = *scene.nitroPickup;
                const neon::Aabb box{{pickup.x - 0.4, pickup.y - 0.4, pickup.z - 0.4},
                                     {pickup.x + 0.4, pickup.y + 0.4, pickup.z + 0.4}};
                if (neon::overlapsDuringStep(player, playerMovement, box, {0.0, 0.0, traveled})) {
                    nitroReady = true;
                    pickupAt += 288.0;
                    pickupLane = 2 - pickupLane;
                }
            }
            scene.playerPosition.x += move;
            scene.playerPosition.y = nextY;
            scene.distance = run.game().distance();
            liftSpeed = nextY > neon::groundY ? liftSpeed - gravity * dt : 0.0;
            boostTime -= boostStep;
            scene.boosting = boostTime > 0.0;
            if (scene.distance > pickupAt + 3.0) {
                pickupAt += 288.0;
                pickupLane = 2 - pickupLane;
            }
            updatePickup();
        }
        glutPostRedisplay();
    }
    glutTimerFunc(16, update, 0);
}
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(960, 540);
    glutCreateWindow("Neon Rush - Cidade Neon");
    glutSetOption(GLUT_ACTION_ON_WINDOW_CLOSE, GLUT_ACTION_GLUTMAINLOOP_RETURNS);

    glClearColor(0.025f, 0.04f, 0.10f, 1.0f);
    glutDisplayFunc(display);
    glutReshapeFunc(neon::resizeScene);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(arrows);
    glutIgnoreKeyRepeat(1);
    glutTimerFunc(16, update, 0);
    glutMainLoop();
    return 0;
}
