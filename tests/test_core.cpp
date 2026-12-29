#include "collision.h"
#include "config.h"
#include "frame_clock.h"
#include "obstacles.h"
#include "race_rules.h"
#include "run.h"
#include "scene.h"
#include "ui.h"

#include <cstdlib>
#include <iostream>
#include <limits>

namespace {
void check(bool condition, const char* description) {
    if (!condition) {
        std::cerr << "Falha: " << description << '\n';
        std::exit(EXIT_FAILURE);
    }
}

void testCollision() {
    using neon::Aabb;
    using neon::overlaps;
    const Aabb box{{0, 0, 0}, {2, 2, 2}};
    check(!overlaps(box, {{3, 3, 3}, {4, 4, 4}}), "separacao completa");
    check(overlaps(box, {{1, 1, 1}, {3, 3, 3}}), "sobreposicao");
    check(overlaps(box, {{2, 0, 0}, {4, 2, 2}}), "contato de face");
    check(overlaps(box, {{2, 2, 2}, {4, 4, 4}}), "contato de vertice");
    check(overlaps(box, {{1, 1, 1}, {1.5, 1.5, 1.5}}), "dimensoes diferentes");
    check(overlaps({{-5, -5, -5}, {-2, -2, -2}}, {{-3, -3, -3}, {-1, -1, -1}}),
          "coordenadas negativas");
    check(!overlaps(box, {{3, 0, 0}, {4, 2, 2}}), "separacao somente em X");
    check(!overlaps(box, {{0, 3, 0}, {2, 4, 2}}), "separacao somente em Y");
    check(!overlaps(box, {{0, 0, 3}, {2, 2, 4}}), "separacao somente em Z");
}

void testFrameClock() {
    using namespace std::chrono_literals;
    neon::FrameClock clock;
    const neon::FrameClock::Clock::time_point start{};
    clock.reset(start);
    check(clock.tick(start + 10ms) == 0.01, "tempo de quadro em segundos");
    check(clock.tick(start + 2s) == 0.05, "atraso longo limitado a 50 ms");
    clock.reset(start + 5s);
    check(clock.tick(start + 5s + 10ms) == 0.01, "retomada sem tempo acumulado");
}

void testObstacles() {
    neon::Obstacles obstacles(42);
    const auto initial = obstacles.boxes().front();
    const neon::Aabb player{{initial.min.x, 0, -1}, {initial.max.x, 1, 1}};
    const neon::Point3 stationary{0, 0, 0};
    for (int step = 0; step < 3; ++step) {
        check(!obstacles.advance(neon::obstacleSpacing, player, stationary),
              "obstaculo ainda distante");
    }
    const double beforeCrash = obstacles.boxes().front().min.z;
    check(obstacles.advance(12, player, stationary), "colisao mesmo ao atravessar o jogador");
    check(obstacles.boxes().front().min.z == beforeCrash, "colisao congela obstaculos");
    check(!obstacles.advance(12, player, stationary, true)
          && obstacles.boxes().front().min.z > beforeCrash, "nitro atravessa e move obstaculos");

    obstacles.reset(42);
    check(obstacles.boxes().size() == 1 && obstacles.boxes().front().min.x == initial.min.x
          && obstacles.boxes().front().min.z == initial.min.z, "reset reproduz geracao inicial");
    const neon::Aabb outsideTrack{{10, 0, -1}, {11, 1, 1}};
    std::array<bool, 3> sawOpening{};
    bool sawTall = false;
    for (int step = 0; step < 1000; ++step) {
        check(!obstacles.advance(1.3, outsideTrack, stationary), "fora da pista sem colisao");
        const auto& boxes = obstacles.boxes();
        check(!boxes.empty() && boxes.size() <= 8, "quantidade de obstaculos limitada");
        for (const auto& box : boxes) {
            sawTall |= box.max.y >= neon::tallObstacleHeight;
        }
        for (std::size_t i = 1; i < boxes.size(); ++i) {
            const double spacing = boxes[i - 1].min.z - boxes[i].min.z;
            if (spacing == 0.0) {
                const auto& left = boxes[i - 1];
                const auto& right = boxes[i];
                check(left.max.x < right.min.x, "paredes ocupam faixas distintas");
                for (std::size_t lane = 0; lane < neon::laneCenters.size(); ++lane) {
                    const double x = neon::laneCenters[lane];
                    if ((x < left.min.x || x > left.max.x) && (x < right.min.x || x > right.max.x)) {
                        sawOpening[lane] = true;
                    }
                }
            } else {
                check(spacing > 23.999 && spacing < 24.001, "espacamento entre fileiras");
            }
        }
    }
    check(sawOpening[0] && sawOpening[1] && sawOpening[2] && sawTall,
          "paredes altas e aberturas nas tres faixas");
}

void testSweptCollision() {
    using neon::Aabb;
    using neon::Point3;
    using neon::overlapsDuringStep;
    const Aabb player{{0, 0, 0}, {1, 1, 1}};
    const Aabb obstacle{{0, 0, -5}, {1, 1, -4}};
    const Point3 stationary{0, 0, 0};

    check(overlapsDuringStep(player, stationary, obstacle, {0, 0, 7}),
          "obstaculo atravessa jogador dentro do subpasso");
    check(overlapsDuringStep(obstacle, {0, 0, 7}, player, stationary),
          "colisao varrida simetrica");
    check(overlapsDuringStep(player, stationary, obstacle, {0, 0, 4}),
          "contato no fim do subpasso");
    check(!overlapsDuringStep(player, stationary, obstacle, {0, 0, 3}),
          "contato apenas em subpasso futuro");
    check(!overlapsDuringStep(player, {0, 0, 7}, obstacle, {0, 0, 7}),
          "mesmo deslocamento sem contato");
    check(!overlapsDuringStep(player, stationary, {{2, 0, -5}, {3, 1, -4}}, {0, 0, 7}),
          "obstaculo atravessa em faixa vizinha");
    check(!overlapsDuringStep(player, {4, 0, 0}, obstacle, {0, 0, 7}),
          "janelas de sobreposicao lateral e longitudinal disjuntas");
    check(overlapsDuringStep(player, stationary, player, {0, 0, 7}),
          "sobreposicao inicial");
}

void testReconstructedRules() {
    check(neon::levelAt(999.9) == 1 && neon::levelAt(1000.0) == 2
          && neon::levelAt(5000.0) == 6, "progressao por quilometro");
    check(neon::speedAt(0.0) == 14.0 && neon::speedAt(600.0) == 31.0
          && neon::speedAt(1000.0) > 31.0, "aceleracao gradual");
    check(neon::nitroDurationFor(24) == 4 && neon::nitroDurationFor(25) == 5
          && neon::nitroDurationFor(50) == 6, "bonus de nitro por moedas");
    check(neon::racePoints(102.9, 2) == 302, "pontos somam distancia e moedas");
    const neon::Aabb overhead{{-4.5, neon::overheadBarrierClearance, -3}, {4.5, 3.8, -2}};
    const neon::Aabb car{{-0.675, 0.06, -1.1}, {0.675, 0.79, 1.1}};
    check(!neon::overlapsDuringStep(car, {0, 0, 0}, overhead, {0, 0, 4})
          && neon::overlapsDuringStep(car, {0, 2, 0}, overhead, {0, 0, 4}),
          "barreira elevada permite passagem por baixo");
}

void testGameAndMenu() {
    using namespace neon;
    Game game;
    game.togglePause();
    game.fatalCollision();
    game.addDistance(10);
    check(game.state() == GameState::Menu && game.distance() == 0, "menu inicial");
    check(menuView(game).title == "NEON RUSH", "texto do menu");
    check(handleMenuAction(game, MenuAction::Start).resetWorld, "iniciar solicita reset");
    check(game.state() == GameState::Playing, "transicao para partida");
    game.addDistance(12.5);
    game.addDistance(-1);
    game.addDistance(std::numeric_limits<double>::infinity());
    game.addDistance(std::numeric_limits<double>::quiet_NaN());
    check(!handleMenuAction(game, MenuAction::Start).resetWorld && game.distance() == 12.5,
          "Enter durante a partida e incrementos invalidos");
    handleMenuAction(game, MenuAction::TogglePause);
    game.addDistance(10);
    game.fatalCollision();
    check(game.state() == GameState::Paused && game.distance() == 12.5, "pausa congela a regra");
    check(menuView(game).title == "PAUSA", "texto de pausa");
    handleMenuAction(game, MenuAction::TogglePause);
    game.addDistance(2);
    game.fatalCollision();
    game.addDistance(100);
    game.togglePause();
    check(game.state() == GameState::GameOver && game.distance() == 14.5, "colisao fatal congela pontos");
    check(menuView(game).title == "GAME OVER" && menuView(game).score == "Distancia 14 m",
          "texto e pontuacao final");
    check(handleMenuAction(game, MenuAction::Restart).resetWorld
          && game.state() == GameState::Playing && game.distance() == 0, "reinicio");
    check(handleMenuAction(game, MenuAction::Exit).exitRequested
          && game.state() == GameState::Playing, "saida delegada ao aplicativo");
    check(!handleMenuAction(game, MenuAction::ReturnToMenu).resetWorld
          && game.state() == GameState::Playing, "retorno ao menu durante partida ignorado");
    game.addDistance(5);
    game.fatalCollision();
    const auto back = handleMenuAction(game, MenuAction::ReturnToMenu);
    check(back.resetWorld && !back.exitRequested && game.state() == GameState::Menu
          && game.distance() == 0, "retorno ao menu solicita reset sem fechar janela");
    check(handleMenuAction(game, MenuAction::Start).resetWorld
          && game.state() == GameState::Playing, "nova partida apos retorno ao menu");
}

void testRun() {
    using namespace neon;
    Run run(42);
    const auto initial = run.obstacleBoxes().front();
    const Aabb player{{initial.min.x, 0, -1}, {initial.max.x, 1, 1}};
    const Point3 stationary{0, 0, 0};
    check(!run.step(1, player, stationary), "menu congela partida");
    check(run.handleAction(MenuAction::Start).resetWorld, "inicia partida integrada");
    check(run.step(24, player, stationary), "passo ativo");
    run.handleAction(MenuAction::TogglePause);
    const auto paused = run.obstacleBoxes().front().min.z;
    check(!run.step(24, player, stationary) && run.game().distance() == 24
          && run.obstacleBoxes().front().min.z == paused, "pausa congela mundo e pontuacao");
    run.handleAction(MenuAction::TogglePause);
    check(run.step(24, player, stationary) && run.step(24, player, stationary),
          "partida continua apos pausa");
    check(!run.step(12, player, stationary) && run.game().state() == GameState::GameOver
          && run.game().distance() == 72, "colisao encerra partida sem pontuar");
    check(run.handleAction(MenuAction::Restart).resetWorld && run.game().distance() == 0
          && run.game().state() == GameState::Playing && run.obstacleBoxes().size() == 1
          && run.obstacleBoxes().front().min.z == initial.min.z, "reinicio restaura mundo");
}
}

int main() {
    testFrameClock();
    testObstacles();
    testRun();
    testCollision();
    testSweptCollision();
    testReconstructedRules();
    testGameAndMenu();
    std::cout << "Testes de tempo, colisao, menu e partida aprovados.\n";
}
