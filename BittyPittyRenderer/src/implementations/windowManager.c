#include "../../include/central.h"

#include <stdint.h>
#include <stddef.h>

char* unicodeToUTF8(const uint32_t* input, size_t length, size_t* outputLength) {
    char* output = malloc(length * 4 + 1);

    if (!output)
        return NULL;

    size_t j = 0;

    for (size_t i = 0; i < length; i++) {
        uint32_t cp = input[i];

        if (cp <= 0x7F) {
            output[j++] = (char)cp;
        }

        else if (cp <= 0x7FF) {
            output[j++] = (char)(0xC0 | (cp >> 6));
            output[j++] = (char)(0x80 | (cp & 0x3F));
        }

        else if (cp <= 0xFFFF &&
                 !(cp >= 0xD800 && cp <= 0xDFFF)) {
            output[j++] = (char)(0xE0 | (cp >> 12));
            output[j++] = (char)(0x80 | ((cp >> 6) & 0x3F));
            output[j++] = (char)(0x80 | (cp & 0x3F));
        }

        else if (cp <= 0x10FFFF && !(cp >= 0xD800 && cp <= 0xDFFF)) {
            output[j++] = (char)(0xF0 | (cp >> 18));
            output[j++] = (char)(0x80 | ((cp >> 12) & 0x3F));
            output[j++] = (char)(0x80 | ((cp >> 6) & 0x3F));
            output[j++] = (char)(0x80 | (cp & 0x3F));
        }

        else {
            free(output);
            return NULL;
        }
    }

    output[j] = '\0';

    if (outputLength)
        *outputLength = j;

    return output;
}

TextWindow* createTextWindow(uint32_t width, uint32_t height, uint32_t resetSymbol, int enableSpaces) {
    TextWindow* w = malloc(sizeof(TextWindow));

    if (w == NULL) {
        return NULL;
    }

    size_t maxSize = width * height;

    w->resetSymbol = resetSymbol;

    w->width = width;
    w->height = height;

    w->enableSpaces = enableSpaces;

    w->framebuffer = malloc(sizeof(uint32_t) * maxSize);

    if (w->framebuffer == NULL) {
        free(w);
        return NULL;
    }
    
    for (size_t i = 0; i < maxSize; i++) {
        w->framebuffer[i] = resetSymbol;
    }

    return w;
}

void destroyTextWindow(TextWindow* w) {
    if (w == NULL) {
        return;
    }

    free(w->framebuffer);
    free(w);
}

void resetTextWindow(TextWindow* w, uint32_t resetSymbol) {
    uint32_t maxSize = w->width * w->height;
    
    for (size_t i = 0; i < maxSize; i++) {
        w->framebuffer[i] = resetSymbol;
    }
}

void drawTextWindow(TextWindow* w) {
    size_t maxSize;

    if (w->enableSpaces == 1) {
        maxSize = (w->width * 2 + 1) * w->height;
    } else {
        maxSize = (w->width + 1) * w->height;
    }

    uint32_t* string = malloc(sizeof(uint32_t) * maxSize);

    if (string == NULL) {
        return;
    }

    size_t i = 0;

    for (int y = 0; y < w->height; y++) {
        for (int x = 0; x < w->width; x++) {
            string[i++] = w->framebuffer[y * w->width + x];

            if (w->enableSpaces == 1) {
                string[i++] = U' ';
            }
        }

        string[i++] = U'\n';
    }

    size_t utf8Length;
    char* utf8 = unicodeToUTF8(string, i, &utf8Length);

    if(utf8 != NULL) {
        lengthPrint(utf8, utf8Length);
        free(utf8);
    }
    
    free(string);
}

void clearTerminal() {
    print("\033[2J\033[H");
}

void resetCursorPos() {
    print("\033[H");
}

void waitNextFrame(uint16_t FPS) {
    if (FPS == 0) {
        return;
    }

    usleep(1000000 / FPS);
}
