#pragma once

// Dependencies
#include <string.h>
#include <unistd.h>
#include <math.h>
#include <stdlib.h>
#include <stdint.h>

// COLOR CODES
#define COLOR_BLACK   0x110000
#define COLOR_RED     0x110001
#define COLOR_GREEN   0x110002
#define COLOR_YELLOW  0x110003
#define COLOR_BLUE    0x110004
#define COLOR_MAGENTA 0x110005
#define COLOR_CYAN    0x110006
#define COLOR_WHITE   0x110007

// windowManager.c structs
typedef struct CoordinateSystem2d {
    float scaleX;
    float scaleY;

    float offsetX;
    float offsetY;
} CoordinateSystem2d;

typedef struct TextWindow {
    uint32_t width;
    uint32_t height;

    uint32_t resetSymbol;
    uint32_t resetColor;

    uint32_t* framebuffer;
    uint32_t* colorbuffer;

    int enableSpaces;
    CoordinateSystem2d CoordinateSystem;
} TextWindow;

// windowManager.c function declarations
TextWindow* createTextWindow(uint32_t width, uint32_t height, uint32_t resetSymbol, uint32_t resetColor, int enableSpaces);
void destroyTextWindow(TextWindow* w);

void resetTextWindow(TextWindow* w, uint32_t resetSymbol, uint32_t resetColor);
void drawTextWindow(TextWindow* w);

void clearTerminal();

void resetCursorPos();
void waitNextFrame(uint16_t FPS);

// rasterizer.c function declarations
typedef struct Vector2d {
    float x;
    float y;
} Vector2d;

typedef struct Line2d {
    Vector2d vertices[2];
    uint32_t symbol;
    uint32_t color;
} Line2d;

typedef struct Triangle2d {
    Vector2d vertices[3];
    uint32_t symbol;
    uint32_t color;
} Triangle2d;

// stringLib.asm function declarations
int getStringLength(const char* string);
char* charToString(const char character);

void print(const char* string);
void lengthPrint(const char* string, int size);

// rasterizer.c function declarations
void setCoordinateSystem2d(TextWindow* w, float left, float right, float up, float down);

void setPoint2d(TextWindow* w, float x, float y, uint32_t symbol, uint32_t color);
void setPointV2d(TextWindow* w, Vector2d v, uint32_t symbol, uint32_t color);

void setPixel(TextWindow* w, uint16_t x, uint16_t y, uint32_t symbol, uint32_t color);

void setLine2d(TextWindow* w, Vector2d v1, Vector2d v2, uint32_t symbol, uint32_t color);
void setLineL2d(TextWindow* w, Line2d l);

void setTriangle2d(TextWindow* w, Vector2d v1, Vector2d v2, Vector2d v3, uint32_t symbol, uint32_t color);
void setTriangleT2d(TextWindow* w, Triangle2d t);
