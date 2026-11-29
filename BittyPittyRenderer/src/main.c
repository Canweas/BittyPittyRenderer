#include "../include/central.h"
#include <stdio.h>

#define SCREEN_WIDTH 11 // 112 WIDTH OF WINDOW XTERM TERMINUS SIZE 8 1366 * 768
#define SCREEN_HEIGHT 11 // 55 HEIGHT OF WINDOW XTERM TERMINUS SIZE 8 1366 * 768

int main(void) {
    Window* w = createWindow(SCREEN_WIDTH, SCREEN_HEIGHT, '.');

    if (w == NULL) {
        return 1;
    }

    setCoordinateSystem(w, 0, 1000, 0, 1000);

    int halfX = roundf((float) SCREEN_WIDTH / 2);
    int halfY = roundf((float) SCREEN_HEIGHT / 2);

    clearTerminal();

    while(1) {
        resetCursorPos();
        resetWindow(w, w->resetSymbol);

        setPixel(w, 499, 499, '#');
        
        drawWindow(w);
        waitNextFrame(30);
    }

    destroyWindow(w);
    return 0;
}
