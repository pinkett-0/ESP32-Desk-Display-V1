#pragma once
#include "M5StickCPlus2.h"
#include "buddy.h"
#include "common.h"
#include "hud.h"


// Screen dimensions
#define W 135
#define H 240
#define CX (W/2)

// Colors
#define DUCK_YELLOW  0xFFE0
#define DUCK_DIM     0x4208
#define DUCK_WHITE   0xFFFF
#define DUCK_CYAN    0x07FF


// Forward declare the render function
void duckRender(PetState state, uint32_t t);