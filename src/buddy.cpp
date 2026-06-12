#include "M5StickCPlus2.h"
#include "buddy.h"
#include <string.h>

// ──────────────── shared geometry ────────────────
const int BUDDY_X_CENTER = 67;
const int BUDDY_CANVAS_W = 135;
const int BUDDY_Y_BASE   = 30;
const int BUDDY_Y_OVERLAY = 6;
const int BUDDY_CHAR_W   = 6;
const int BUDDY_CHAR_H   = 8;

// ──────────────── shared colors ────────────────
const uint16_t BUDDY_BG     = 0x0000;
const uint16_t BUDDY_BLACK  = 0x0000;
const uint16_t BUDDY_HEART  = 0xF810;
const uint16_t BUDDY_PINK   = 0xFB1E;
const uint16_t BUDDY_DIM    = 0x8410;
const uint16_t BUDDY_YEL    = 0xFFE0;
const uint16_t BUDDY_WHITE  = 0xFFFF;
const uint16_t BUDDY_CYAN   = 0x07FF;
const uint16_t BUDDY_GREEN  = 0x07E0;
const uint16_t BUDDY_PURPLE = 0xF01F;
const uint16_t BUDDY_RED    = 0xF800;
const uint16_t BUDDY_BLUE   = 0x041F;



// Print one line centered around BUDDY_X_CENTER, optionally x-offset.
void buddyPrintLine(const char* line, int yPx, uint16_t color, int xOff) {
  StickCP2.Display.setTextColor(color);
  StickCP2.Display.setTextSize(1);
  int lineW = strlen(line) * BUDDY_CHAR_W;
  int startX = BUDDY_X_CENTER - (lineW / 2) + xOff;
  StickCP2.Display.setCursor(startX, yPx);
  StickCP2.Display.print(line);
}

// Print N-line sprite block. yOffset is added to BUDDY_Y_BASE for the top row.
void buddyPrintSprite(const char* const* lines, uint8_t nLines, int yOffset, uint16_t color, int xOff) {
  for (uint8_t i = 0; i < nLines; ++i) {
    buddyPrintLine(lines[i], BUDDY_Y_BASE + yOffset + i * BUDDY_CHAR_H, color, xOff);
  }
}

// Set sprite text color directly + cursor (for ad-hoc particle drawing).
void buddySetCursor(int x, int y) {
  StickCP2.Display.setCursor(x, y);
}

void buddySetColor(uint16_t fg) {
  StickCP2.Display.setTextColor(fg);
}

void buddyPrint(const char* s) {
  StickCP2.Display.print(s);
}
