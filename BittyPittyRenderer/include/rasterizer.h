#pragma once

#include "central.h"

typedef struct Vector2d {
    float x;
    float y;
} Vector2d;

typedef struct Line2d {
    Vector2d vertices[2];
    char symbol;
} Line2d;

typedef struct Triangle2d {
    Vector2d vertices[3];
    char symbol;
} Triangle2d;

void setCoordinateSystem2d(Window* w, float left, float right, float up, float down);

void setPoint2d(Window* w, float x, float y, char symbol);
void setPointV2d(Window* w, Vector2d v, char symbol);

void setPixel(Window* w, uint16_t x, uint16_t y, char symbol);

void setLine2d(Window* w, Vector2d v1, Vector2d v2, char symbol);
void setLineL2d(Window* w, Line2d l);

void setTriangle2d(Window* w, Vector2d v1, Vector2d v2, Vector2d v3, char symbol);
void setTriangleT2d(Window* w, Triangle2d t);
