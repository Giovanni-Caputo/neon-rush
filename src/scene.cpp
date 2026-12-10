#include "scene.h"

#include <GL/freeglut.h>

namespace neon {
void resizeScene(int width, int height) {
    // Exercício do grupo: atualize a viewport e a projeção perspectiva.
    // Proteja a divisão pela altura quando a janela for minimizada.
    (void)width;
    (void)height;
}

void drawScene(const SceneView& scene) {
    // Exercício do grupo: configure câmera e profundidade antes de desenhar.
    // Use segments.front().nearZ como início da pista e playerPosition
    // como origem das transformações do carro.
    (void)scene;
}
}
