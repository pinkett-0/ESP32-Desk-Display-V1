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


// Forward declare the render function
void octopusRender(PetState state, uint32_t t);