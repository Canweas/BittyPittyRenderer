#include "../../include/central.h"

void setCoordinateSystem2d(Window* w, float left, float right, float up, float down) {
    w->coordinateSystem.scaleX = (w->width - 1.0f) / (right - left);
    w->coordinateSystem.scaleY = (w->height - 1.0f) / (up - down);

    w->coordinateSystem.offsetX = (-left) * w->coordinateSystem.scaleX;
    w->coordinateSystem.offsetY = (up) * w->coordinateSystem.scaleY;
}

void setPoint2d(Window* w, float x, float y, char symbol) {
    int newX = roundf(x * w->coordinateSystem.scaleX + w->coordinateSystem.offsetX);
    int newY = roundf(-y * w->coordinateSystem.scaleY + w->coordinateSystem.offsetY);

    if (newX >= w->width || newY >= w->height || newX < 0 || newY < 0) {
        return;
    }

    w->framebuffer[newY * w->width + newX] = symbol;
}

void setPointV2d(Window* w, Vector2d v, char symbol) {
    int newX = roundf(v.x * w->coordinateSystem.scaleX + w->coordinateSystem.offsetX);
    int newY = roundf(-v.y * w->coordinateSystem.scaleY + w->coordinateSystem.offsetY);

    if (newX >= w->width || newY >= w->height || newX < 0 || newY < 0) {
        return;
    }

    w->framebuffer[newY * w->width + newX] = symbol;
}

void setPixel(Window* w, uint16_t x, uint16_t y, char symbol) {
    if (x >= w->width || y >= w->height) {
        return;
    }

    w->framebuffer[y * w->width + x] = symbol;
}

void setLine2d(Window* w, Vector2d v1, Vector2d v2, char symbol) {
    int x0 = roundf(v1.x * w->coordinateSystem.scaleX + w->coordinateSystem.offsetX);
    int y0 = roundf(-v1.y * w->coordinateSystem.scaleY + w->coordinateSystem.offsetY);

    int x1 = roundf(v2.x * w->coordinateSystem.scaleX + w->coordinateSystem.offsetX);
    int y1 = roundf(-v2.y * w->coordinateSystem.scaleY + w->coordinateSystem.offsetY);

    int dx = abs(x1 - x0);
    int dy = abs(y1 - y0);

    int sx = x0 < x1 ? 1 : -1;
    int sy = y0 < y1 ? 1 : -1;

    int error = dx - dy;

    while (1) {
        setPixel(w, x0, y0, symbol);

        if (x0 == x1 && y0 == y1)
            break;

        int e2 = 2 * error;

        if (e2 > -dy) {
            error -= dy;
            x0 += sx;
        }

        if (e2 < dx) {
            error += dx;
            y0 += sy;
        }
    }
}

void setLineL2d(Window* w, Line2d l) {
    setLine2d(w, l.vertices[0], l.vertices[1], l.symbol);
}

void setTriangle2d(Window* w, Vector2d v1, Vector2d v2, Vector2d v3, char symbol) {
    setLine2d(w, v1, v2, symbol);
    setLine2d(w, v2, v3, symbol);
    setLine2d(w, v3, v1, symbol);
}

void setTriangleT2d(Window* w, Triangle2d t) {
    setTriangle2d(w, t.vertices[0], t.vertices[1], t.vertices[2], t.symbol);
}
