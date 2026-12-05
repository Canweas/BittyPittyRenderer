#include "../include/central.h"
#include <stdio.h>

#define SCREEN_WIDTH 110 // Change based on your terminal width
#define SCREEN_HEIGHT 57 // Change based on your terminal height

int main(void) {
    Window* w = createWindow(SCREEN_WIDTH, SCREEN_HEIGHT, '.', 0);

    if (w == NULL) {
        return 1;
    }

    char input;

    setCoordinateSystem2d(w, -1.0f, 1.0f, 1.0f, -1.0f);
    clearTerminal();

    while(1) {
        resetCursorPos();
        resetWindow(w, w->resetSymbol);

        setPoint2d(w, 0.5f, 0.5f, '#');

        drawWindow(w);
        
        waitNextFrame(60);
    }

    destroyWindow(w);
    return 0;
}
