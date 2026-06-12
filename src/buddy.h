#pragma once
#include "M5StickCPlus2.h"
#include "buddy.h"
#include "common.h"
#include "hud.h"

// basic screen dimensions 
#define W 135
#define H 240
#define CX (W/2)


//basically just merge all the pet.h files here, that contain arbitrary colors 

// global values shared across all pets =====================================================

//geometry 
const int BUDDY_X_CENTER = 67;
const int BUDDY_CANVAS_W = 135;
const int BUDDY_Y_BASE   = 30;
const int BUDDY_Y_OVERLAY = 6;
const int BUDDY_CHAR_W   = 6;
const int BUDDY_CHAR_H   = 8;

//colors  
const uint16_t BUDDY_BG          = 0x0000;
const uint16_t BUDDY_BLACK       = 0x0000;
const uint16_t BUDDY_HEART       = 0xF810;
const uint16_t BUDDY_PINK        = 0xFB1E;
const uint16_t BUDDY_DIM         = 0x8410;
const uint16_t BUDDY_YELLOW      = 0xFFE0;
const uint16_t BUDDY_WHITE       = 0xFFFF;
const uint16_t BUDDY_CYAN        = 0x07FF;
const uint16_t BUDDY_GREEN       = 0x07E0;
const uint16_t BUDDY_PURPLE      = 0xF01F;
const uint16_t BUDDY_RED         = 0xF800;
const uint16_t BUDDY_BLUE        = 0x041F;
const uint16_t BUDDY_DIMWHITE    = 0x4208;
const uint16_t BUDDY_LIGHTBLUE   = 0x4DDB;
const uint16_t BUDDY_BROWN       = 0xC2A6;




// forward declarations for each pet 
void duckRender(PetState state, uint32_t t);
void sharkRender(PetState state, uint32_t t);
void catRender(PetState state, uint32_t t);
void octopusRender(PetState state, uint32_t t);