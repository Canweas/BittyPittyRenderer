#include "../../../include/BittyPittyRenderer.h"

typedef struct Pixel {
    uint16_t x;
    uint16_t y;
} Pixel;

float triangleArea(Pixel a, Pixel b, Pixel c) {
    float abx = b.x - a.x;
    float aby = b.y - a.y;

    float acx = c.x - a.x;
    float acy = c.y - a.y;

    return (float)(abx * acy - aby * acx) * 0.5f;
}

void setCoordinateSystem2d(TextWindow* w, float left, float right, float up, float down) {
    w->coordinateSystem.scaleX = (w->width - 1.0f) / (right - left);
    w->coordinateSystem.scaleY = (w->height - 1.0f) / (up - down);

    w->coordinateSystem.offsetX = (-left) * w->coordinateSystem.scaleX;
    w->coordinateSystem.offsetY = (up) * w->coordinateSystem.scaleY;
}

void setPoint2d(TextWindow* w, float x, float y, uint32_t symbol, uint32_t color) {
    int newX = roundf(x * w->coordinateSystem.scaleX + w->coordinateSystem.offsetX);
    int newY = roundf(-y * w->coordinateSystem.scaleY + w->coordinateSystem.offsetY);

    if (newX >= w->width || newY >= w->height || newX < 0 || newY < 0) {
        return;
    }

    setPixel(w, newX, newY, symbol, color);
}

void setPointV2d(TextWindow* w, Vector2d v, uint32_t symbol, uint32_t color) {
    setPoint2d(w, v.x, v.y, symbol, color);
}

void setPixel(TextWindow* w, uint16_t x, uint16_t y, uint32_t symbol, uint32_t color) {
    if (x >= w->width || y >= w->height) {
        return;
    }

    w->framebuffer[y * w->width + x] = symbol;
    w->colorbuffer[y * w->width + x] = color;
}

void setLine2d(TextWindow* w, Vector2d v1, Vector2d v2, uint32_t symbol, uint32_t color) {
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
        setPixel(w, x0, y0, symbol, color);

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

void setLineL2d(TextWindow* w, Line2d l) {
    setLine2d(w, l.vertices[0], l.vertices[1], l.symbol, l.color);
}

void setTriangle2d(TextWindow* w, Vector2d v1, Vector2d v2, Vector2d v3, uint32_t symbol, uint32_t color) {
    Pixel p1;
    Pixel p2;
    Pixel p3;

    p1.x = roundf(v1.x * w->coordinateSystem.scaleX + w->coordinateSystem.offsetX);
    p1.y = roundf(-v1.y * w->coordinateSystem.scaleY + w->coordinateSystem.offsetY);

    p2.x = roundf(v2.x * w->coordinateSystem.scaleX + w->coordinateSystem.offsetX);
    p2.y = roundf(-v2.y * w->coordinateSystem.scaleY + w->coordinateSystem.offsetY);

    p3.x = roundf(v3.x * w->coordinateSystem.scaleX + w->coordinateSystem.offsetX);
    p3.y = roundf(-v3.y * w->coordinateSystem.scaleY + w->coordinateSystem.offsetY);

    int minX = (int)fminf(fminf(p1.x, p2.x), p3.x);
    int minY = (int)fminf(fminf(p1.y, p2.y), p3.y);

    int maxX = (int)fmaxf(fmaxf(p1.x, p2.x), p3.x);
    int maxY = (int)fmaxf(fmaxf(p1.y, p2.y), p3.y);

    Pixel pixel;

    float totalArea = triangleArea(p1, p2, p3);

    float a;
    float b;
    float c;

    for (int y = minY; y <= maxY; y++) {
        for (int x = minX; x <= maxX; x++) { 
            pixel.x = x;
            pixel.y = y;

            a = triangleArea(pixel, p2, p3) / totalArea;
            b = triangleArea(p1, pixel, p3) / totalArea;
            c = triangleArea(p1, p2, pixel) / totalArea;

            if (!(a < 0 || b < 0 || c < 0)) {
                setPixel(w, x, y, symbol, color);
            }
        }
    }
}

void setTriangleT2d(TextWindow* w, Triangle2d t) {
    setTriangle2d(w, t.vertices[0], t.vertices[1], t.vertices[2], t.symbol, t.color);
}
