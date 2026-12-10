#include "config.h"
#include "scene.h"

#include <GL/freeglut.h>

#include <algorithm>

namespace {
const std::vector<neon::TrackSegment> segments{{5.0}};
const std::vector<neon::Aabb> obstacles;
int lane = neon::initialLane;
neon::SceneView scene{{neon::laneCenters[neon::initialLane], neon::groundY, neon::playerZ},
                            segments, obstacles};

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    neon::drawScene(scene);
    glutSwapBuffers();
}

void moveLane(int change) {
    lane = std::clamp(lane + change, 0, static_cast<int>(neon::laneCenters.size()) - 1);
    scene.playerPosition.x = neon::laneCenters[lane];
    glutPostRedisplay();
}

void keyboard(unsigned char key, int, int) {
    if (key == 27) glutLeaveMainLoop();
    if (key == 'a' || key == 'A') moveLane(-1);
    if (key == 'd' || key == 'D') moveLane(1);
}

void arrows(int key, int, int) {
    if (key == GLUT_KEY_LEFT) moveLane(-1);
    if (key == GLUT_KEY_RIGHT) moveLane(1);
}
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(960, 540);
    glutCreateWindow("Neon Rush - Pista 3D");
    glutSetOption(GLUT_ACTION_ON_WINDOW_CLOSE, GLUT_ACTION_GLUTMAINLOOP_RETURNS);

    glClearColor(0.025f, 0.04f, 0.10f, 1.0f);
    glutDisplayFunc(display);
    glutReshapeFunc(neon::resizeScene);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(arrows);
    glutIgnoreKeyRepeat(1);
    glutMainLoop();
    return 0;
}
