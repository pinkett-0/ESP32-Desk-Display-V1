#include "buddy.h"

static void drawFrame(const char* const lines[], int count, int yOffset = 0) {
  StickCP2.Display.setTextColor(BUDDY_LIGHTBLUE, BLACK);
  StickCP2.Display.setTextSize(1);
  int lineH = 12;
  int totalH = count * lineH;
  int startY = (HUD_Y / 2) - (totalH / 2) + yOffset;
  for (int i = 0; i < count; i++) {
    int strW = strlen(lines[i]) * 6;
    int startX = (W - strW) / 2;
    StickCP2.Display.setCursor(startX, startY + i * lineH);
    StickCP2.Display.print(lines[i]);
  }
}

static void doSleep(uint32_t t) {
  static const char* const BREATHE[4] = { "     /|            ", "_--~~~  ~~---___.´/", "~_--_(( ___----~~\\", "     '\\|           "  };
  static const char* const DREAM[4]   = { "     /|            ", "_--~~~  ~~---___.´/", "~_^^_(( ___----~~\\", "     '\\|           "  };

  const char* const* P[2] = { BREATHE, DREAM };
  static const uint8_t SEQ[] = { 0,0,0,1,0,0,0,1,0,0 };
  uint8_t beat = (t / 5) % sizeof(SEQ);
  drawFrame(P[SEQ[beat]], 4);

  // Z particles
  int p1 = t % 10;
  int p2 = (t + 4) % 10;
  StickCP2.Display.setTextColor(BUDDY_DIMWHITE, BLACK);
  StickCP2.Display.setCursor(CX - 2 + p1, 34 - p1 * 2);
  StickCP2.Display.print("z");
  StickCP2.Display.setTextColor(BUDDY_WHITE, BLACK);
  StickCP2.Display.setCursor(CX + 0 + p2, 36 - p2);
  StickCP2.Display.print("Z");
}

static void doIdle(uint32_t t) {
  static const char* const REST[4]       = { "       /|          ", "_--~~~  ~~---___.´/", "~-_o_(( ___----~~\\", "     '\\|           " };
  static const char* const LOOK_L[4]     = { "     /|            ", "_--~~~  ~~---___.´/", "~-0__(( ___----~~\\", "     '\\|           " };
  static const char* const LOOK_R[4]     = { "       /|          ", "_--~~~  ~~---___.´/", "~-_0_(( ___----~~\\", "     '\\|           " };
  static const char* const BLINK[4]      = { "     /|            ", "_--~~~  ~~---___.´/", "~-_^_(( ___----~~\\", "     '\\|           " };
  static const char* const BITE[4]       = { "      /|           ", "_--~~~  ~~---___.´/", "~__^_(( ___----~~\\", " vv  '\\|           " };
  static const char* const SURPRISE[4]   = { "   !!  /|          ", "_--~~~  ~~---___.´/", "~__o_(( ___----~~\\", " vv  '\\|           " };

  const char* const* P[6] = { REST, LOOK_L, LOOK_R, BLINK, BITE, SURPRISE };
  static const uint8_t SEQ[] = { 0,0,0,1,0,2,0,3,0,4,0,0,5,5,0,0,1,0,2,0,3,0 };
  uint8_t beat = (t / 5) % sizeof(SEQ);
  drawFrame(P[SEQ[beat]], 4);
}


void sharkRender(PetState state, uint32_t t) {
  switch(state) {
    case STATE_SLEEP:     doSleep(t);     break;
    case STATE_IDLE:      doIdle(t);      break;
    default:              doIdle(t);      break;
  }
  StickCP2.Display.setTextSize(1.5);
  StickCP2.Display.setTextColor(0xFFFF, BLACK);
  StickCP2.Display.setCursor(8, HUD_Y - 30);
  StickCP2.Display.print("Shark");
}