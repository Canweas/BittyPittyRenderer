#include "../include/central.h"
#include <stdio.h>

#define SCREEN_WIDTH 51 // 112 WIDTH OF WINDOW XTERM TERMINUS SIZE 8 1366 * 768
#define SCREEN_HEIGHT 51 // 55 HEIGHT OF WINDOW XTERM TERMINUS SIZE 8 1366 * 768

int main(void) {
    Window* w = createWindow(SCREEN_WIDTH, SCREEN_HEIGHT, '.', 0);

    if (w == NULL) {
        return 1;
    }

    setCoordinateSystem(w, -1.0, 1.0, 1.0, -1.0);

    clearTerminal();

    Line2d l;

    l.vertices[0] = (Vector2d) {0, 0};
    l.vertices[1] = (Vector2d) {1, 1};

    l.symbol = '#';

    while(1) {
        resetCursorPos();
        resetWindow(w, w->resetSymbol);

        setLineL2d(w, l);

        drawWindow(w);
        waitNextFrame(30);
    }

    destroyWindow(w);
    return 0;
}
