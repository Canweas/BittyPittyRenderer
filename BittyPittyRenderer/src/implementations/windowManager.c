#include "../../../include/BittyPittyRenderer.h"

char* getANSICode(uint32_t i) {
    switch (i) {
        case COLOR_BLACK:   return "\033[30m";
        case COLOR_RED:     return "\033[31m";
        case COLOR_GREEN:   return "\033[32m";
        case COLOR_YELLOW:  return "\033[33m";
        case COLOR_BLUE:    return "\033[34m";
        case COLOR_MAGENTA: return "\033[35m";
        case COLOR_CYAN:    return "\033[36m";
        case COLOR_WHITE:   return "\033[37m";

        default: return NULL;
    }
}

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

TextWindow* createTextWindow(uint32_t width, uint32_t height, uint32_t resetSymbol, uint32_t resetColor, int enableSpaces) {
    TextWindow* w = malloc(sizeof(TextWindow));

    if (w == NULL) {
        return NULL;
    }

    size_t maxSize = width * height;

    w->resetSymbol = resetSymbol;
    w->resetColor = resetColor;

    w->width = width;
    w->height = height;

    w->enableSpaces = enableSpaces;

    w->CoordinateSystem = (CoordinateSystem2d) {1, 1, 0, 0};

    w->framebuffer = malloc(sizeof(uint32_t) * maxSize);

    if (w->framebuffer == NULL) {
        free(w);
        return NULL;
    }

    w->colorbuffer = malloc(sizeof(uint32_t) * maxSize);

    if (w->colorbuffer == NULL) {
        free(w);
        free(w->framebuffer);
        return NULL;
    }
     
    for (size_t i = 0; i < maxSize; i++) {
        w->framebuffer[i] = resetSymbol;
    }

    for (size_t i = 0; i < maxSize; i++) {
        w->colorbuffer[i] = resetColor;
    }

    return w;
}

void destroyTextWindow(TextWindow* w) {
    if (w == NULL) {
        return;
    }

    free(w->framebuffer);
    free(w->colorbuffer);
    free(w);
}

void resetTextWindow(TextWindow* w, uint32_t resetSymbol, uint32_t resetColor) {
    uint32_t maxSize = w->width * w->height;
    
    for (size_t i = 0; i < maxSize; i++) {
        w->framebuffer[i] = resetSymbol;
        w->colorbuffer[i] = resetColor;
    }
}

void drawTextWindow(TextWindow* w) {
    size_t maxSize = (w->width * (w->enableSpaces ? 2 : 1) + 1) * w->height;

    uint32_t* string = malloc(sizeof(uint32_t) * maxSize);
    uint32_t* colors = malloc(sizeof(uint32_t) * maxSize);

    if (string == NULL || colors == NULL) {
        free(string);
        free(colors);
        return;
    }

    size_t i = 0;

    for (int y = 0; y < w->height; y++) {
        for (int x = 0; x < w->width; x++) {
            size_t index = y * w->width + x;

            string[i] = w->framebuffer[index];
            colors[i++] = w->colorbuffer[index];

            if (w->enableSpaces == 1) {
                string[i] = U' ';
                colors[i++] = w->colorbuffer[index];
            }
        }

        string[i] = U'\n';
        colors[i++] = 0;
    }

    char* utf8 = malloc(maxSize * 16);

    if (utf8 == NULL) {
        free(string);
        free(colors);
        return;
    }

    size_t pos = 0;
    uint32_t currentColor = 0;

    for (size_t j = 0; j < i; j++) {
        if (colors[j] != currentColor) {
            const char* ansi = getANSICode(colors[j]);

            if (ansi != NULL) {
                size_t len = strlen(ansi);
                memcpy(utf8 + pos, ansi, len);
                pos += len;
            }

            currentColor = colors[j];
        }

        size_t len;
        char* character = unicodeToUTF8(&string[j], 1, &len);

        if (character != NULL) {
            memcpy(utf8 + pos, character, len);
            pos += len;
            free(character);
        }
    }

    const char* reset = "\033[0m";
    memcpy(utf8 + pos, reset, strlen(reset));
    pos += strlen(reset);

    utf8[pos] = '\0';

    lengthPrint(utf8, pos);

    free(utf8);
    free(string);
    free(colors);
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

