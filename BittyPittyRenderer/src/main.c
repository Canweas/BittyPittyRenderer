#include "../include/central.h"
#include <stdio.h>

#define SCREEN_WIDTH 147 // Change based on your terminal width
#define SCREEN_HEIGHT 72 // Change based on your terminal height

int main(void) {
    Window* w = createWindow(SCREEN_WIDTH, SCREEN_HEIGHT, '.', 0);

    if (w == NULL) {
        return 1;
    }

    Vector2d vertices[6] = {
        {-0.5f, -0.5f}, {0.5f, -0.5f}, {-0.5f, 0.5f},
        {0.5f, -0.5f}, {0.5f, 0.5f}, {-0.5f, 0.5f}
    };

    setCoordinateSystem2d(w, -1.0f, 1.0f, 1.0f, -1.0f);
    clearTerminal();

    while(1) {
        resetCursorPos();
        resetWindow(w, w->resetSymbol);

        setTriangle2d(w, vertices[0], vertices[1], vertices[2], '#');
        setTriangle2d(w, vertices[3], vertices[4], vertices[5], '#');

        drawWindow(w);
        
        waitNextFrame(60);
    }

    destroyWindow(w);
    return 0;
}
