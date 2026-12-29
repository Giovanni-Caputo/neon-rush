#include "hud.h"

#include <GL/freeglut.h>

#include <algorithm>
#include <array>
#include <string>
#include <string_view>

namespace neon {
namespace {
struct Color { float red, green, blue; };
constexpr Color ink{0.037f, 0.044f, 0.088f};
constexpr Color panel{0.095f, 0.11f, 0.18f};
constexpr Color white{0.81f, 0.86f, 0.95f};
constexpr Color cyan{0.18f, 0.90f, 0.98f};
constexpr Color pink{0.98f, 0.34f, 0.72f};
constexpr Color gold{0.99f, 0.74f, 0.24f};

void plate(float x, float y, float width, float height, Color color, float opacity = 1.0f) {
    glColor4f(color.red, color.green, color.blue, opacity);
    glBegin(GL_QUADS);
    glVertex2f(x, y);
    glVertex2f(x + width, y);
    glVertex2f(x + width, y + height);
    glVertex2f(x, y + height);
    glEnd();
}

void text(float x, float y, float size, std::string_view value, Color color, bool centered = false) {
    constexpr float strokeHeight = 119.05f;
    constexpr float advance = 104.76f;
    const float scale = size / strokeHeight;
    if (centered) x -= static_cast<float>(value.size()) * advance * scale * 0.5f;
    glColor3f(color.red, color.green, color.blue);
    glPushMatrix();
    glTranslatef(x, y, 0);
    glScalef(scale, -scale, 1);
    for (unsigned char character : value) {
        glutStrokeCharacter(GLUT_STROKE_MONO_ROMAN, character);
    }
    glPopMatrix();
}

void menuRow(int index, int selected, float y, std::string_view label) {
    const bool active = index == selected;
    plate(298, y, 364, 33, active ? cyan : panel);
    text(480, y + 23, 17, label, active ? ink : white, true);
}

void menu(const HudView& view) {
    plate(0, 0, 960, 540, ink, 0.46f);
    plate(156, 102, 648, 365, ink, 0.94f);
    plate(156, 102, 648, 2, view.state == GameState::GameOver ? pink : cyan);
    if (view.state == GameState::Menu) {
        text(480, 174, 54, "NEON RUSH", cyan, true);
        text(480, 206, 22, "CORRIDA LUNAR", pink, true);
        text(480, 241, 17, "SETAS OU A/D  MUDAR FAIXA", white, true);
        text(480, 263, 17, "ESPACO  JATO", white, true);
        if (view.lastPoints > 0 || view.record > 0) {
            text(480, 291, 17, "ULTIMA  " + std::to_string(view.lastPoints) +
                               "     RECORDE  " + std::to_string(view.record), gold, true);
        }
        menuRow(0, view.selection, 323, "INICIAR");
        menuRow(1, view.selection, 362, view.music ? "COM MUSICA" : "SEM MUSICA");
        menuRow(2, view.selection, 401, "SAIR");
    } else {
        const bool paused = view.state == GameState::Paused;
        text(480, 176, 44, paused ? "PAUSA" : "FIM DE CORRIDA", paused ? cyan : pink, true);
        text(480, 220, 17, paused ? "CORRIDA ATUAL" :
             view.newRecord ? "NOVO RECORDE DA SESSAO" : "RESULTADO DA CORRIDA", gold, true);
        text(218, 245, 15, "PONTOS", white);
        text(422, 245, 15, "DISTANCIA", white);
        text(614, 245, 15, "MOEDAS", white);
        text(218, 273, 28, std::to_string(view.points), cyan);
        text(422, 273, 28, std::to_string(view.distance) + " M", white);
        text(614, 273, 28, std::to_string(view.coins), gold);
        if (!paused) text(480, 301, 17, "RECORDE DA SESSAO  " + std::to_string(view.record), white, true);
        menuRow(0, view.selection, 323, paused ? "CONTINUAR" : "JOGAR DE NOVO");
        menuRow(1, view.selection, 362, paused ? "REINICIAR" : "MENU PRINCIPAL");
        menuRow(2, view.selection, 401, "SAIR");
    }
    text(480, 486, 15, "ENTER PARA CONFIRMAR", white, true);
}

void race(const HudView& view) {
    plate(23, 22, 490, 71, ink, 0.92f);
    plate(23, 22, 490, 2, cyan);
    constexpr std::array<float, 3> x{40, 222, 369};
    text(x[0], 49, 15, "PONTOS", white);
    text(x[1], 49, 15, "DISTANCIA", white);
    text(x[2], 49, 15, "MOEDAS", white);
    text(x[0], 78, 29, std::to_string(view.points), cyan);
    text(x[1], 78, 29, std::to_string(view.distance) + " M", white);
    text(x[2], 78, 29, std::to_string(view.coins), gold);
    plate(710, 22, 228, 71, ink, 0.92f);
    plate(710, 22, 228, 2, pink);
    text(727, 51, 16, "NIVEL " + std::to_string(view.level), white);
    text(879, 51, 16, std::to_string(view.activeSeconds > 0 ? view.activeSeconds : view.nitroSeconds)
                         + " S", cyan);
    text(727, 74, 15, view.activeSeconds > 0 ? "NITRO ATIVO" : "NITRO [B]", cyan);
    for (int i = 0; i < 4; ++i) {
        plate(853 + i * 17.0f, 65, 13, 8, view.charge >= (i + 1) * 25 ? cyan : panel);
    }
    if (view.nitroBonus) text(480, 129, 18, "25 MOEDAS   NITRO +1 S", gold, true);
}
}

void drawHud(const HudView& view) {
    glPushAttrib(GL_ENABLE_BIT | GL_COLOR_BUFFER_BIT | GL_LINE_BIT);
    glDisable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    glOrtho(0, 960, 540, 0, -1, 1);
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();
    const float scale = (std::min)(glutGet(GLUT_WINDOW_WIDTH) / 960.0f,
                                  glutGet(GLUT_WINDOW_HEIGHT) / 540.0f);
    glLineWidth(scale >= 1.5f ? 1.5f : 1.0f);
    if (view.state == GameState::Playing) race(view);
    else menu(view);
    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
    glPopAttrib();
}
}
