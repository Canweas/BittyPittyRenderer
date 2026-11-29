#include "../include/central.h"
#include <stdio.h>

#define SCREEN_WIDTH 93 // Change based on your terminal width
#define SCREEN_HEIGHT 53 // Change based on your terminal height

Vector2d vertices[3] = {
    (Vector2d) {-0.5f, -0.5f},
    (Vector2d) {0.5f, -0.5f},
    (Vector2d) {0.0f, 0.5f}
};

int main(void) {
    Window* w = createWindow(SCREEN_WIDTH, SCREEN_HEIGHT, '.', 0);

    if (w == NULL) {
        return 1;
    }

    setCoordinateSystem(w, -1.0, 1.0, 1.0, -1.0);

    clearTerminal();

    while(1) {
        resetCursorPos();
        resetWindow(w, w->resetSymbol);

        setTriangle2d(w, vertices[0], vertices[1], vertices[2], '#');

        drawWindow(w);
        waitNextFrame(30);
    }

    destroyWindow(w);
    return 0;
}
