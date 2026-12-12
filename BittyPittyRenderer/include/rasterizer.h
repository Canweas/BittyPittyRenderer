#pragma once

#include "central.h"

typedef struct Vector2d {
    float x;
    float y;
} Vector2d;

typedef struct Line2d {
    Vector2d vertices[2];
    uint32_t symbol;
} Line2d;

typedef struct Triangle2d {
    Vector2d vertices[3];
    uint32_t symbol;
} Triangle2d;

void setCoordinateSystem2d(TextWindow* w, float left, float right, float up, float down);

void setPoint2d(TextWindow* w, float x, float y, uint32_t symbol);
void setPointV2d(TextWindow* w, Vector2d v, uint32_t symbol);

void setPixel(TextWindow* w, uint16_t x, uint16_t y, uint32_t symbol);

void setLine2d(TextWindow* w, Vector2d v1, Vector2d v2, uint32_t symbol);
void setLineL2d(TextWindow* w, Line2d l);

void setTriangle2d(TextWindow* w, Vector2d v1, Vector2d v2, Vector2d v3, uint32_t symbol);
void setTriangleT2d(TextWindow* w, Triangle2d t);
