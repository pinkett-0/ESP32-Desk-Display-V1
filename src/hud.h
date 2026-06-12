#pragma once
#include "M5StickCPlus2.h"
#include "common.h"

// beginning definitions 

#define HUD_Y 130  // where the bottom half starts

// pre-drawn heart shape since the display doesn't support custom heart-shapes. ==========================================

static void tinyHeart(int x, int y, bool filled, uint16_t col) {
  if (filled) {
    StickCP2.Display.fillCircle(x - 2, y, 2, col);
    StickCP2.Display.fillCircle(x + 2, y, 2, col);
    StickCP2.Display.fillTriangle(x - 4, y + 1, x + 4, y + 1, x, y + 5, col);
  } else {
    StickCP2.Display.fillCircle(x - 2, y, 2, col);
    StickCP2.Display.fillCircle(x + 2, y, 2, col);
    StickCP2.Display.drawLine(x - 4, y + 1, x, y + 5, col);
    StickCP2.Display.drawLine(x + 4, y + 1, x, y + 5, col);
  }
}

// printing indicator headers ====================================================================================================

 inline void renderHUD(PetState state) {
  // Health bar label
  StickCP2.Display.setTextSize(1);
  StickCP2.Display.setTextColor(0x4208, BLACK);
  StickCP2.Display.setCursor(8, HUD_Y - 5);
  StickCP2.Display.print("health");

  // State name
  StickCP2.Display.setTextSize(1.2);
  StickCP2.Display.setTextColor(0xFFFF, BLACK);
  StickCP2.Display.setCursor(100, HUD_Y - 28);
  StickCP2.Display.print(stateName(state));

  // Energy bar label 
  StickCP2.Display.setTextSize(1);
  StickCP2.Display.setTextColor(0x4208, BLACK);
  StickCP2.Display.setCursor(8, HUD_Y + 35);
  StickCP2.Display.print("energy");

  // Hunger bar label 
  StickCP2.Display.setTextSize(1);
  StickCP2.Display.setTextColor(0x4208, BLACK);
  StickCP2.Display.setCursor(8, HUD_Y + 15);
  StickCP2.Display.print("hunger");

  //social level 
  StickCP2.Display.setTextSize(1);
  StickCP2.Display.setTextColor(0x4208, BLACK);
  StickCP2.Display.setCursor(8, HUD_Y + 80);
  StickCP2.Display.print(stateSocial(state));

// creating physical indicators ================================================================================================

  // Energy bar — 5 blocks, filled based on energyLevel
  uint8_t energyLevel_val = energyLevel(state);
  for (int i = 0; i < 5; i++) {
    int x = 52 + i * 14;
    int y = HUD_Y + 36;
    if (i < energyLevel_val) {
      // filled block — color shifts from blue to yellow to green
      uint16_t col;
      if (i < 2)      col = 0xFFE0;  // yellow
      else            col = 0xFFE0;  // yellow
      StickCP2.Display.fillRect(x, y, 10, 8, col);  // here, fillRect is just fill rectangle!
    } else {
      // empty block
      StickCP2.Display.drawRect(x, y, 10, 8, 0x4208);
    }
  }

  // hunger level inspired by minecraft 
  uint8_t hungerLevel_val = hungerLevel(state);
  for (int i = 0; i < 6; i++) {
    int x = 55 + i * 13;  // adjusted for circle center
    int y = HUD_Y + 19;   // adjusted for circle center
    if (i < hungerLevel_val) {
    // filled circle
    uint16_t col = 0xFFE0;  // yellow
    StickCP2.Display.fillCircle(x, y, 3, col);  //fillCircle command exists funnily enough. the other repo used it but differently. 
  } else {
    // empty circle outline
    StickCP2.Display.drawCircle(x, y, 3, 0x4208);
    }
  }

  // health level, inspired by minecraft + original claude repo
  uint8_t healthLevel_val = healthLevel(state);
  for (int i = 0; i < 4; i++) {
    int x = 60 + i * 18;  // heart center x
    int y = HUD_Y - 2;   // heart center y
    if (i < healthLevel_val) {
      // filled heart
      uint16_t col = 0xFA20;  // claude repo color
      tinyHeart(x, y, true, col);
    } else {
      // empty heart outline
      tinyHeart(x, y, false, 0x4208);
    }
  }

  // level rectangle from claude repo. they should all be low levels. the duck lowest level, 1, cat 2, and shark 10. lol bc sharks are predators 
  uint8_t PetLevel_val = PetLevel(state);
    int rectX = 8;
    int rectY = HUD_Y + 55;
    int rectWidth = 40;
    int rectHeight = 16;
    int cornerRadius = 3;
      uint16_t bgColor = 0xFA20;  // background color should be orange/coral 
      StickCP2.Display.fillRoundRect(rectX, rectY, rectWidth, rectHeight, cornerRadius, bgColor);
      StickCP2.Display.setTextSize(1);
      StickCP2.Display.setTextColor(0xFFFF, 0xFA20);  // text color with same background
      StickCP2.Display.setCursor(rectX + 5, rectY + 5);  // position text inside
      StickCP2.Display.print("Lv "); //minute spacing bc of preference
      StickCP2.Display.print(PetLevel_val);  // value updates with your state
}





