#include "buddy.h"

static void drawFrame(const char* const lines[], int count, int yOffset = 0) {
  StickCP2.Display.setTextColor(BUDDY_YELLOW, BLACK);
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
  static const char* const TUCK[5]    = { "            ", "            ", "    __      ", "  <(-_)_)   ", " ~~~~~~~~~~ " };
  static const char* const BREATHE[5] = { "            ", "    __      ", "  <(-_)_)   ", "  ~~~~~~~~  ", "   ~~~~~~   " };
  static const char* const SNORE[5]   = { "            ", "    __      ", "  <(o.)_)   ", "  ~~~~~~~~  ", "   ~~~~~~   " };
  static const char* const DRIFT_L[5] = { "            ", "   __       ", " <(-_)_)    ", " ~~~~~~~~~~ ", "  ~~~~~~~~  " };
  static const char* const DRIFT_R[5] = { "            ", "     __     ", "   <(-_)_)  ", " ~~~~~~~~~~ ", "  ~~~~~~~~  " };
  static const char* const DREAM[5]   = { "            ", "    __      ", "  <(uu)_)   ", " ~~~~~~~~~~ ", "  ~~~~~~~~  " };

  const char* const* P[6] = { TUCK, BREATHE, SNORE, DRIFT_L, DRIFT_R, DREAM };
  static const uint8_t SEQ[] = { 0,0,1,0,1,2,1,0,1,0,1,3,3,4,4,3,4,0,0,1,5,1,1 };
  uint8_t beat = (t / 5) % sizeof(SEQ);
  drawFrame(P[SEQ[beat]], 5);

  // Z particles
  int p1 = t % 10;
  int p2 = (t + 4) % 10;
  StickCP2.Display.setTextColor(BUDDY_DIM, BLACK);
  StickCP2.Display.setCursor(CX - 2 + p1, 34 - p1 * 2);
  StickCP2.Display.print("z");
  StickCP2.Display.setTextColor(BUDDY_WHITE, BLACK);
  StickCP2.Display.setCursor(CX + 0 + p2, 36 - p2);
  StickCP2.Display.print("Z");
}

static void doIdle(uint32_t t) {
  static const char* const REST[5]    = { "            ", "    __      ", "  <(o )___  ", "   (  ._>   ", "    `--'    " };
  static const char* const LOOK_L[5]  = { "            ", "    __      ", " <<(o )___  ", "   (  ._>   ", "    `--'    " };
  static const char* const LOOK_R[5]  = { "            ", "    __      ", "  <( o)___  ", "   (  ._>   ", "    `--'    " };
  static const char* const BLINK[5]   = { "            ", "    __      ", "  <(- )___  ", "   (  ._>   ", "    `--'    " };
  static const char* const QUACK[5]   = { "            ", "    __      ", "  <O(o)___  ", "   (  ._>   ", "    `--'    " };
  static const char* const SHAKE[5]   = { "            ", "    __      ", "  <(o )___  ", "  ~(  ._>~  ", "   ~`--'~   " };

  const char* const* P[6] = { REST, LOOK_L, LOOK_R, BLINK, QUACK, SHAKE };
  static const uint8_t SEQ[] = { 0,0,0,1,0,2,0,3,0,4,0,0,5,5,0,0,1,0,2,0,3,0 };
  uint8_t beat = (t / 5) % sizeof(SEQ);
  drawFrame(P[SEQ[beat]], 5);
}


void duckRender(PetState state, uint32_t t) {
  switch(state) {
    case STATE_SLEEP:     doSleep(t);     break;
    case STATE_IDLE:      doIdle(t);      break;
    default:              doIdle(t);      break;
  }
  StickCP2.Display.setTextSize(1.5);
  StickCP2.Display.setTextColor(0xFFFF, BLACK);
  StickCP2.Display.setCursor(8, HUD_Y - 30);
  StickCP2.Display.print("Duck");
}