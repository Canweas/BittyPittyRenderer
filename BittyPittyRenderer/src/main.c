#include "../include/central.h"
#include <stdio.h>

#define SCREEN_WIDTH 203 // Change based on your terminal width
#define SCREEN_HEIGHT 102 // Change based on your terminal height

typedef struct Screen {
    float left;
    float right;
    float up;
    float down;
} Screen;

int main(void) {
    Screen screen = {-1.0f, 1.0f, 1.0f, -1.0f};

    TextWindow* w = createTextWindow(SCREEN_WIDTH, SCREEN_HEIGHT, U' ', 0);

    if (w == NULL) {
        return 1;
    }

    Triangle2d t;

    t.vertices[0] = (Vector2d){-0.5f, -0.5f};
    t.vertices[1] = (Vector2d){0.5f, -0.5f};
    t.vertices[2] = (Vector2d){0.0f, 0.5f};
    
    t.symbol = U'█';
    t.color = COLOR_GREEN;

    setCoordinateSystem2d(w, screen.left, screen.right, screen.up, screen.down);
    clearTerminal();

    while(1) {
        resetCursorPos();
        resetTextWindow(w, w->resetSymbol);

        setTriangleT2d(w, t);

        drawTextWindow(w);
        waitNextFrame(60);
    }

    destroyTextWindow(w);
    return 0;
}
