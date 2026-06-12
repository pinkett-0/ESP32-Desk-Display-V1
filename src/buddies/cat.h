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
#define CAT_BROWN   0xC2A6
#define CAT_DIM     0x4208
#define CAT_WHITE   0xFFFF
#define CAT_CYAN    0x07FF


// Forward declare the render function
void catRender(PetState state, uint32_t t);