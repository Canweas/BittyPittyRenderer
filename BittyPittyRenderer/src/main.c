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
        {-0.5, -0.5, 0.5},
        {0.5, -0.5, 0.5},
        {0.5, 0.5, 0.5},
        {-0.5, 0.5, 0.5},

        {-0.5, -0.5, -0.5},
        {0.5, -0.5, -0.5},
        {0.5, 0.5, -0.5},
        {-0.5, 0.5, -0.5},
    };

    int edges[12][2] = {
        {0, 1}, {1, 2}, {2, 3}, {3, 0},
        {4, 5}, {5, 6}, {6, 7}, {7, 4},
        {0, 4}, {1, 5}, {2, 6}, {3, 7}
    };

    int triangles[12][3] = {
        // Front face
        {0, 1, 2}, {0, 2, 3},

        // Back face
        {4, 6, 5}, {4, 7, 6},

        // Bottom face
        {0, 5, 1}, {0, 4, 5},

        // Top face
        {2, 7, 3}, {2, 6, 7},

        // Left face
        {0, 3, 7}, {0, 7, 4},

        // Right face
        {1, 5, 6}, {1, 6, 2}
    };

    Window* w = createWindow(SCREEN_WIDTH, SCREEN_HEIGHT, '.', 0);

    if (w == NULL) {
        return 1;
    }

    float j = 0;

    setCoordinateSystem2d(w, screen.left, screen.right, screen.up, screen.down);
    clearTerminal();

    while(1) {
        j += 0.005f;

        resetCursorPos();
        resetWindow(w, w->resetSymbol);
        Vector3d transformed[8];

        for (int i = 0; i < 8; i++) {
            Vector3d v = rotateX(cube[i], j);
            v = rotateY(v, j);

            v.z += 2.4f;

            transformed[i] = v;
        }

        for (int i = 0; i < 12; i++) {
            int a = triangles[i][0];
            int b = triangles[i][1];
            int c = triangles[i][2];

            setTriangle2d(
                w,
                projectTo2d(screen, transformed[a]),
                projectTo2d(screen, transformed[b]),
                projectTo2d(screen, transformed[c]),
                '@'
            );
        }

        drawWindow(w);
        waitNextFrame(60);
    }

    destroyWindow(w);
    return 0;
}
