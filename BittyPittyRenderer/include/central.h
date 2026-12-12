#pragma once

// Dependencies
#include <stdint.h>
#include <malloc.h>
#include <string.h>
#include <unistd.h>
#include <math.h>
#include <stdlib.h>
#include <wchar.h>

// custom libraries
#include "stringLib.h"
#include "windowManager.h"
#include "rasterizer.h"

// COLOR simple struct
#define COLOR uint32_t

// COLOR CODES
#define COLOR_BLACK   0x110000
#define COLOR_RED     0x110001
#define COLOR_GREEN   0x110002
#define COLOR_YELLOW  0x110003
#define COLOR_BLUE    0x110004
#define COLOR_MAGENTA 0x110005
#define COLOR_CYAN    0x110006
#define COLOR_WHITE   0x110007
