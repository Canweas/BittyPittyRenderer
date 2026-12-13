#include "../../include/BittyPittyRenderer.h"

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

    float inc = 0;
    
    float angles[3];

    angles[0] = atan2f(t.vertices[0].x, t.vertices[0].y);
    angles[1] = atan2f(t.vertices[1].x, t.vertices[1].y);
    angles[2] = atan2f(t.vertices[2].x, t.vertices[2].y);

    while(1) {
        resetCursorPos();
        resetTextWindow(w, w->resetSymbol);

        for (int i = 0; i < 3; i++) {
            t.vertices[i].x = 0.0f + cos(inc + angles[i]) * 0.5f;
            t.vertices[i].y = 0.0f + sin(inc + angles[i]) * 0.5f;
        }

        setTriangleT2d(w, t);
        setPoint2d(w, 0.0f, 0.0f, U'█', COLOR_WHITE);

        drawTextWindow(w);
        waitNextFrame(60);

        inc += 0.01f;
    }

    destroyTextWindow(w);
    return 0;
}
