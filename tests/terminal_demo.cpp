#include "config.h"
#include "frame_clock.h"
#include "run.h"

#include <algorithm>
#include <array>
#include <chrono>
#include <iostream>
#include <thread>

#ifdef _WIN32
#define NOMINMAX
#include <conio.h>
#include <windows.h>
#else
#include <poll.h>
#include <termios.h>
#include <unistd.h>
#endif

namespace {
class Terminal {
public:
    Terminal() {
#ifdef _WIN32
        if (GetConsoleMode(output_, &saved_)) {
            active_ = SetConsoleMode(output_, saved_ | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
        }
#else
        if (tcgetattr(STDIN_FILENO, &saved_) == 0) {
            auto mode = saved_;
            mode.c_lflag &= ~(ICANON | ECHO | ISIG);
            active_ = tcsetattr(STDIN_FILENO, TCSANOW, &mode) == 0;
        }
#endif
    }

    ~Terminal() {
        if (!active_) {
            return;
        }
        std::cout << "\033[?25h\n" << std::flush;
#ifdef _WIN32
        SetConsoleMode(output_, saved_);
#else
        tcsetattr(STDIN_FILENO, TCSANOW, &saved_);
#endif
    }

    bool active() const { return active_; }

    int key() const {
#ifdef _WIN32
        if (!_kbhit()) {
            return -1;
        }
        const int value = _getch();
        if (value == 0 || value == 224) {
            _getch();
            return -1;
        }
        return value;
#else
        pollfd input{STDIN_FILENO, POLLIN, 0};
        unsigned char value{};
        if (poll(&input, 1, 0) > 0 && read(STDIN_FILENO, &value, 1) == 1) {
            return value;
        }
        return -1;
#endif
    }

private:
    bool active_ = false;
#ifdef _WIN32
    HANDLE output_ = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD saved_{};
#else
    termios saved_{};
#endif
};

void draw(const neon::Run& run, int lane) {
    constexpr int rows = 16;
    std::array<std::array<char, 3>, rows> track{};
    for (auto& row : track) {
        row.fill(' ');
    }
    for (const auto& box : run.obstacleBoxes()) {
        const double centerX = (box.min.x + box.max.x) / 2;
        const double centerZ = (box.min.z + box.max.z) / 2;
        if (centerZ > 0) {
            continue;
        }
        const int row = std::clamp(rows - 1 + static_cast<int>(centerZ / 5), 0, rows - 1);
        const auto column = static_cast<int>((centerX + 3) / 3);
        track[row][column] = 'X';
    }
    track.back()[lane] = '@';
    const auto view = neon::menuView(run.game());
    std::cout << "\033[HNEON RUSH | Protótipo de terminal\033[K\n";
    for (const auto& row : track) {
        std::cout << "| " << row[0] << " | " << row[1] << " | " << row[2] << " |\033[K\n";
    }
    std::cout << view.title << ' ' << view.score << "\033[K\n"
              << "Enter iniciar | A/D desviar | P pausa | R reiniciar | M menu | Q sair\033[K\n"
              << std::flush;
}
}

int main() {
    using namespace neon;
    using namespace std::chrono_literals;
    Terminal terminal;
    if (!terminal.active()) {
        std::cerr << "Abra o prototipo em um terminal interativo.\n";
        return 1;
    }
    Run run(42);
    int lane = initialLane;
    int targetLane = lane;
    FrameClock clock;
    std::cout << "\033[2J\033[?25l";
    while (true) {
        const int key = terminal.key();
        MenuResult action;
        if (key == 'q' || key == 'Q' || key == 3) {
            break;
        }
        if (key == '\r' || key == '\n') action = run.handleAction(MenuAction::Start);
        if (key == 'p' || key == 'P') {
            run.handleAction(MenuAction::TogglePause);
            clock.reset();
        }
        if (key == 'r' || key == 'R') action = run.handleAction(MenuAction::Restart);
        if (key == 'm' || key == 'M') action = run.handleAction(MenuAction::ReturnToMenu);
        if (action.resetWorld) {
            lane = targetLane = initialLane;
            clock.reset();
        }
        const double elapsed = clock.tick();
        if (run.game().state() == GameState::Playing) {
            if (key == 'a' || key == 'A') targetLane = std::max(0, lane - 1);
            if (key == 'd' || key == 'D') targetLane = std::min(2, lane + 1);
            const double x = laneCenters[lane];
            const Aabb player{{x - 0.5, 0, -0.7}, {x + 0.5, 1, 0.7}};
            const double speed = std::min(28.0, 16.0 + run.game().distance() / 60);
            if (run.step(speed * elapsed, player, {laneCenters[targetLane] - x, 0, 0})) {
                lane = targetLane;
            }
        }
        draw(run, lane);
        std::this_thread::sleep_for(40ms);
    }
}
