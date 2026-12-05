#pragma once

#include "central.h"

typedef struct coordinateSystem2d {
    float scaleX;
    float scaleY;

    float offsetX;
    float offsetY;

} coordinateSystem2d;

typedef struct Window {
    uint16_t width;
    uint16_t height;

    char resetSymbol;
    char* framebuffer;

    int enableSpaces;
    coordinateSystem2d coordinateSystem;

} Window;

Window* createWindow(uint16_t width, uint16_t height, char resetSymbol, int enableSpaces);
void destroyWindow(Window* w);

void resetWindow(Window* w, char resetSymbol);
void drawWindow(Window* w);

void clearTerminal();

void resetCursorPos();
void waitNextFrame(uint16_t FPS);

