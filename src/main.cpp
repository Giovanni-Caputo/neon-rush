#include "config.h"
#include "frame_clock.h"
#include "hud.h"
#include "race_rules.h"
#include "run.h"
#include "scene.h"

#include <GL/freeglut.h>

#include <algorithm>
#include <cmath>
#include <filesystem>

#ifdef _WIN32
#include <windows.h>
#include <mmsystem.h>
#endif

namespace {
const std::vector<neon::TrackSegment> segments{{5.0}};
neon::Run run(42);
neon::FrameClock clock;
int lane = neon::initialLane;
double liftSpeed = 0.0;
double boostTime = 0.0;
double padTime = 0.0;
int nitroCharge = 0;
int coins = 0;
int selection = 0;
bool musicEnabled = false;
bool newRecord = false;
double nitroNotice = 0.0;
std::uint64_t record = 0;
std::uint64_t lastPoints = 0;
std::filesystem::path musicPath;
struct Pickup {
    double at;
    int lane;
    double interval;
};
Pickup nitro{188.0, 0, 144.0};
Pickup coin{116.0, 2, 48.0};
bool showTiming = false;
using Clock = neon::FrameClock::Clock;
Clock::time_point lastFrame{};
Clock::time_point nextUpdate{};
constexpr auto updatePeriod = std::chrono::microseconds(16667);
double frameMs = 0.0;
double drawMs = 0.0;
double worstFrameMs = 0.0;
neon::SceneView scene{{neon::laneCenters[neon::initialLane], neon::groundY, neon::playerZ},
                      segments, run.obstacleBoxes(), 0.0, false, std::nullopt, std::nullopt};

std::optional<neon::Point3> pickupPosition(const Pickup& pickup) {
    const double z = scene.distance - pickup.at;
    if (z < neon::spawnZ) return std::nullopt;
    return neon::Point3{neon::laneCenters[pickup.lane], 0.55, z};
}

bool updatePickup(Pickup& pickup, const neon::Aabb& player, const neon::Point3& movement,
                  double traveled) {
    const auto position = pickupPosition(pickup);
    bool collected = false;
    if (position) {
        const auto [x, y, z] = *position;
        const neon::Aabb box{{x - 0.4, y - 0.4, z - 0.4}, {x + 0.4, y + 0.4, z + 0.4}};
        collected = neon::overlapsDuringStep(player, movement, box, {0.0, 0.0, traveled});
    }
    if (collected || scene.distance + traveled > pickup.at + 3.0) {
        pickup.at += pickup.interval;
        pickup.lane = (pickup.lane + 1) % static_cast<int>(neon::laneCenters.size());
    }
    return collected;
}

int nitroDuration() {
    return neon::nitroDurationFor(coins);
}

std::uint64_t points() {
    return neon::racePoints(run.game().distance(), coins);
}

void finishRun() {
    lastPoints = points();
    newRecord = lastPoints > record;
    record = std::max(record, lastPoints);
    selection = 0;
}

void toggleMusic(bool enabled) {
#ifdef _WIN32
    if (!enabled) {
        PlaySoundW(nullptr, nullptr, 0);
        musicEnabled = false;
        return;
    }
    musicEnabled = !musicPath.empty() &&
                   PlaySoundW(musicPath.c_str(), nullptr,
                              SND_FILENAME | SND_ASYNC | SND_LOOP | SND_NODEFAULT);
#else
    (void)enabled;
#endif
}

void drawTiming() {
    if (!showTiming) return;
    glDisable(GL_DEPTH_TEST);
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    glOrtho(0, glutGet(GLUT_WINDOW_WIDTH), 0, glutGet(GLUT_WINDOW_HEIGHT), -1, 1);
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();
    glColor3f(0.88f, 0.97f, 1.0f);
    glRasterPos2i(16, 16);
    const std::string timing = "Quadro " + std::to_string(static_cast<int>(frameMs)) +
        " ms | pico " + std::to_string(static_cast<int>(worstFrameMs)) +
        " ms | desenho + troca " + std::to_string(static_cast<int>(drawMs)) +
        " ms | F4 " + (scene.lowDetail ? "reduzido" : "normal");
    for (unsigned char character : timing) glutBitmapCharacter(GLUT_BITMAP_8_BY_13, character);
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
        worstFrameMs = std::max(worstFrameMs, frameMs);
    }
    lastFrame = now;
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    neon::drawScene(scene);
    neon::drawHud({run.game().state(), points(), lastPoints, record,
                   static_cast<std::uint64_t>(run.game().distance()), coins,
                   neon::levelAt(run.game().distance()), nitroCharge, selection, nitroDuration(),
                   static_cast<int>(std::ceil(boostTime)), musicEnabled, newRecord,
                   nitroNotice > 0.0});
    drawTiming();
    glutSwapBuffers();
    drawMs = std::chrono::duration<double, std::milli>(Clock::now() - now).count();
}

void moveLane(int change) {
    if (run.game().state() != neon::GameState::Playing) return;
    lane = std::clamp(lane + change, 0, static_cast<int>(neon::laneCenters.size()) - 1);
}

void action(neon::MenuAction command) {
    selection = 0;
    if (run.handleAction(command).resetWorld) {
        lane = neon::initialLane;
        scene.playerPosition.x = neon::laneCenters[lane];
        scene.playerPosition.y = neon::groundY;
        scene.distance = 0.0;
        scene.boosting = false;
        liftSpeed = 0.0;
        boostTime = 0.0;
        padTime = 0.0;
        nitroCharge = 0;
        coins = 0;
        nitroNotice = 0.0;
        newRecord = false;
        nitro = {188.0, 0, 144.0};
        coin = {116.0, 2, 48.0};
        scene.nitroPickup = pickupPosition(nitro);
        scene.coinPickup = pickupPosition(coin);
        scene.nitroWarning = false;
    }
    clock.reset();
    lastFrame = {};
    glutPostRedisplay();
}

void confirmSelection() {
    using neon::GameState;
    using neon::MenuAction;
    const auto state = run.game().state();
    if (state == GameState::Menu) {
        if (selection == 0) action(MenuAction::Start);
        if (selection == 1) toggleMusic(!musicEnabled);
        if (selection == 2) glutLeaveMainLoop();
    } else if (state == GameState::Paused) {
        if (selection == 0) action(MenuAction::TogglePause);
        if (selection == 1) action(MenuAction::Restart);
        if (selection == 2) glutLeaveMainLoop();
    } else if (state == GameState::GameOver) {
        if (selection == 0) action(MenuAction::Restart);
        if (selection == 1) action(MenuAction::ReturnToMenu);
        if (selection == 2) glutLeaveMainLoop();
    }
    glutPostRedisplay();
}

void keyboard(unsigned char key, int, int) {
    if (key == 27) {
        glutLeaveMainLoop();
        return;
    }
    if (key == 'a' || key == 'A') moveLane(-1);
    if (key == 'd' || key == 'D') moveLane(1);
    if (key == '\r' || key == '\n') confirmSelection();
    if (key == 'p' || key == 'P') action(neon::MenuAction::TogglePause);
    if (key == 'r' || key == 'R') action(neon::MenuAction::Restart);
    if (key == 'm' || key == 'M') action(neon::MenuAction::ReturnToMenu);
    if (run.game().state() != neon::GameState::Playing) return;
    if (key == ' ' && scene.playerPosition.y == neon::groundY && liftSpeed == 0.0) {
        liftSpeed = 10.0;
    }
    if ((key == 'b' || key == 'B') && nitroCharge == 100 && boostTime == 0.0) {
        nitroCharge = 0;
        boostTime = nitroDuration();
        scene.boosting = true;
    }
}

void arrows(int key, int, int) {
    if (run.game().state() != neon::GameState::Playing) {
        if (key == GLUT_KEY_UP) selection = (selection + 2) % 3;
        if (key == GLUT_KEY_DOWN) selection = (selection + 1) % 3;
    }
    if (key == GLUT_KEY_LEFT) moveLane(-1);
    if (key == GLUT_KEY_RIGHT) moveLane(1);
    if (key == GLUT_KEY_F3 || key == GLUT_KEY_F4) {
        worstFrameMs = 0.0;
        lastFrame = {};
        if (key == GLUT_KEY_F3) showTiming = !showTiming;
        else scene.lowDetail = !scene.lowDetail;
    }
    glutPostRedisplay();
}

void update(int) {
    const double dt = clock.tick();
    if (dt > 0.0 && run.game().state() == neon::GameState::Playing) {
        const auto& position = scene.playerPosition;
        const double move = std::clamp(neon::laneCenters[lane] - position.x,
                                       -16.0 * dt, 16.0 * dt);
        const neon::Aabb player{{position.x - 0.675, position.y + 0.06, position.z - 1.1},
                                {position.x + 0.675, position.y + 0.79, position.z + 1.1}};
        constexpr double gravity = 20.0;
        const double nextY = std::max(neon::groundY, position.y + liftSpeed * dt
                                                       - 0.5 * gravity * dt * dt);
        const double boostStep = std::min(dt, boostTime);
        const double padStep = std::min(dt, padTime);
        const double traveled = neon::speedAt(run.game().distance()) * dt + 7.0 * boostStep + 3.0 * padStep;
        const neon::Point3 playerMovement{move, nextY - position.y, 0.0};
        bool crossedPad = false;
        const auto& obstacles = run.obstacleBoxes();
        for (std::size_t i = 1; i < obstacles.size(); ++i) {
            const auto& first = obstacles[i - 1];
            const auto& second = obstacles[i];
            if (first.min.z != second.min.z) continue;
            const double gap = position.z - (first.max.z + 6.0);
            if (gap <= 0.0 || gap > traveled) continue;
            const double fraction = gap / traveled;
            const double x = position.x + move * fraction;
            const double y = position.y + playerMovement.y * fraction;
            const double opening = -(first.min.x + first.max.x + second.min.x + second.max.x) / 2;
            if (y <= 0.12 && std::abs(x - opening) <= 1.05) crossedPad = true;
        }
        if (run.step(traveled, player, playerMovement, boostTime > 0.0)) {
            if (updatePickup(nitro, player, playerMovement, traveled)) {
                nitroCharge = std::min(100, nitroCharge + 25);
            }
            if (updatePickup(coin, player, playerMovement, traveled)) {
                ++coins;
                if (coins % neon::coinsPerNitroSecond == 0) nitroNotice = 2.0;
            }
            scene.playerPosition.x += move;
            scene.playerPosition.y = nextY;
            scene.distance = run.game().distance();
            liftSpeed = nextY > neon::groundY ? liftSpeed - gravity * dt : 0.0;
            boostTime -= boostStep;
            padTime = crossedPad ? 2.0 : padTime - padStep;
            nitroNotice = std::max(0.0, nitroNotice - dt);
            scene.boosting = boostTime > 0.0 || padTime > 0.0;
            scene.nitroWarning = boostTime > 0.0 && boostTime <= 2.0
                                 && std::fmod(boostTime, 0.4) < 0.2;
            scene.nitroPickup = pickupPosition(nitro);
            scene.coinPickup = pickupPosition(coin);
        } else if (run.game().state() == neon::GameState::GameOver) {
            finishRun();
        }
        glutPostRedisplay();
    }
    const auto now = Clock::now();
    nextUpdate += updatePeriod;
    if (nextUpdate + updatePeriod < now) {
        nextUpdate = now + updatePeriod;
    }
    const auto wait = std::max(std::chrono::milliseconds(1),
                               std::chrono::ceil<std::chrono::milliseconds>(nextUpdate - now));
    glutTimerFunc(static_cast<unsigned>(wait.count()), update, 0);
}
}

int main(int argc, char** argv) {
#ifdef _WIN32
    wchar_t executable[MAX_PATH]{};
    const DWORD length = GetModuleFileNameW(nullptr, executable, MAX_PATH);
    if (length > 0 && length < MAX_PATH) {
        musicPath = std::filesystem::path(executable).parent_path() / L"trilha.wav";
    }
#endif
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(960, 540);
    glutCreateWindow("Neon Rush - Corrida Lunar (Reconstrucao)");
    glutSetOption(GLUT_ACTION_ON_WINDOW_CLOSE, GLUT_ACTION_GLUTMAINLOOP_RETURNS);

    glClearColor(0.025f, 0.04f, 0.10f, 1.0f);
    glutDisplayFunc(display);
    glutReshapeFunc(neon::resizeScene);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(arrows);
    glutIgnoreKeyRepeat(1);
    nextUpdate = Clock::now();
    glutTimerFunc(0, update, 0);
    toggleMusic(true);
    glutMainLoop();
    toggleMusic(false);
    return 0;
}
