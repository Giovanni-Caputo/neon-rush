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
double boostCharge = 1.0;
neon::SceneView scene{{neon::laneCenters[neon::initialLane], neon::groundY, neon::playerZ},
                      segments, run.obstacleBoxes()};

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
    print(height - 108, "Espaco: jato  |  B: boost");
    print(height - 134, "Boost " + std::to_string(static_cast<int>(boostCharge * 100)) + "%");
    print(height - 160, "Nivel " + std::to_string(difficultyLevel()));
    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
    glEnable(GL_DEPTH_TEST);
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    neon::drawScene(scene);
    drawHud();
    glutSwapBuffers();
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
        boostCharge = 1.0;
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
    if ((key == 'b' || key == 'B') && boostCharge >= 1.0) {
        boostCharge = 0.0;
        boostTime = 0.9;
    }
}

void arrows(int key, int, int) {
    if (key == GLUT_KEY_LEFT) moveLane(-1);
    if (key == GLUT_KEY_RIGHT) moveLane(1);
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
        if (run.step(speed * dt + 7.0 * boostStep, player, {move, nextY - position.y, 0.0})) {
            scene.playerPosition.x += move;
            scene.playerPosition.y = nextY;
            scene.distance = run.game().distance();
            liftSpeed = nextY > neon::groundY ? liftSpeed - gravity * dt : 0.0;
            boostTime -= boostStep;
            boostCharge = std::min(1.0, boostCharge + (dt - boostStep) / 5.0);
            scene.boosting = boostTime > 0.0;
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
