#pragma once
#include "central.h"

typedef struct coordinateSystem2d {
    float scaleX;
    float scaleY;

    float offsetX;
    float offsetY;
} coordinateSystem2d;

typedef struct TextWindow {
    uint32_t width;
    uint32_t height;

    uint32_t resetSymbol;
    uint32_t* framebuffer;
    uint32_t* colorbuffer;

    int enableSpaces;
    coordinateSystem2d coordinateSystem;
} TextWindow;

TextWindow* createTextWindow(uint32_t width, uint32_t height, uint32_t resetSymbol, int enableSpaces);
void destroyTextWindow(TextWindow* w);

void resetTextWindow(TextWindow* w, uint32_t resetSymbol);
void drawTextWindow(TextWindow* w);

void clearTerminal();

void resetCursorPos();
void waitNextFrame(uint16_t FPS);
