#pragma once

#include "central.h"

typedef struct Vector2d {
    float x;
    float y;
} Vector2d;

typedef struct Line2d {
    Vector2d vertices[2];
    char symbol;
} Line;

typedef struct Triangle2d {
    Vector2d vertices[3];
    char symbol;
} Triangle2d;

void setCoordinateSystem(Window* w, float left, float right, float up, float down);

void setPixel(Window* w, float x, float y, char symbol);
void setPixelV(Window* w, Vector2d v, char symbol);

void setLine(Window* w, Vector2d v1, Vector2d v2, char symbol);
void setLineL(Window* w, Line l);

void setTriangle(Window* w, Vector2d v1, Vector2d v2, Vector2d v3, char symbol);
void setTriangleT(Window* w, Triangle2d t);
