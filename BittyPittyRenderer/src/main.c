#include "../include/central.h"
#include <stdio.h>

#define SCREEN_WIDTH 316 // Change based on your terminal width
#define SCREEN_HEIGHT 140 // Change based on your terminal heigh

typedef struct Screen {
    float left;
    float right;
    float up;
    float down;
} Screen;

typedef struct Vector3d {
    float x;
    float y;
    float z;
} Vector3d;

Vector2d projectTo2d(Screen s, Vector3d v) {
    float near_width = s.right - s.left;
    float near_height = s.up - s.down;

    float scaleX = near_width / v.z;
    float scaleY = near_height / v.z;

    Vector2d result;

    result.x = v.x * scaleX;
    result.y = v.y * scaleY;

    return result;
}

Vector3d rotateY(Vector3d v, float angle) {
    Vector3d result;

    float c = cosf(angle);
    float s = sinf(angle);

    result.x = v.x * c + v.z * s;
    result.y = v.y;
    result.z = -v.x * s + v.z * c;

    return result;
}

Vector3d rotateX(Vector3d v, float angle) {
    Vector3d result;

    float c = cosf(angle);
    float s = sinf(angle);

    result.x = v.x;
    result.y = v.y * c - v.z * s;
    result.z = v.y * s + v.z * c;

    return result;
}

int main(void) {
    Screen screen = {-1.0f, 1.0f, 1.0f, -1.0f};

    Vector3d cube[8] = {
        {-0.5, -0.5, 0.0},
        {0.5, -0.5, 0.0},
        {0.5, 0.5, 0.0},
        {-0.5, 0.5, 0.0},

        {-0.5, -0.5, 0.5},
        {0.5, -0.5, 0.5},
        {0.5, 0.5, 0.5},
        {-0.5, 0.5, 0.5},
    };

    int edges[12][2] = {
        {0, 1}, {1, 2}, {2, 3}, {3, 0},
        {4, 5}, {5, 6}, {6, 7}, {7, 4},
        {0, 4}, {1, 5}, {2, 6}, {3, 7}
    };

    Window* w = createWindow(SCREEN_WIDTH, SCREEN_HEIGHT, ' ', 0);

    if (w == NULL) {
        return 1;
    }

    float j = 0;

    setCoordinateSystem2d(w, screen.left, screen.right, screen.up, screen.down);
    clearTerminal();

    while(1) {
        j += 0.05f;

        resetCursorPos();
        resetWindow(w, w->resetSymbol);

        for (int i = 0; i < 12; i++) {
            int a = edges[i][0];
            int b = edges[i][1];

            Vector3d rotated0 = rotateX(cube[a], j);
            Vector3d rotated1 = rotateX(cube[b], j);

            rotated0.z += 2.0f;
            rotated1.z += 2.0f;

            Vector2d p1 = projectTo2d(screen, rotated0);
            Vector2d p2 = projectTo2d(screen, rotated1);

            setLine2d(w, p1, p2, '#');
        }

        drawWindow(w);
        waitNextFrame(60);
    }

    destroyWindow(w);
    return 0;
}
