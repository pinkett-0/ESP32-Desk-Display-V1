#pragma once
#include "M5StickCPlus2.h"
#include "buddy.h"
#include "common.h"
#include "hud.h"
#include "duck.h"


// Screen dimensions
#define W 135
#define H 240
#define CX (W/2)

// Colors
#define SHARK_BLUE    0x4DDB  // steel blue
#define SHARK_LTBLUE  0x867F  // lighter blue/grey
#define SHARK_WHITE   0xFFFF  // white
#define SHARK_DIM     0x4208  // dark grey for shadows
#define SHARK_CYAN    0x07FF  // bright cyan (for water effects)

// Forward declare the render function
void sharkRender(PetState state, uint32_t t);