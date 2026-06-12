#include "buddy.h"


static void drawFrame(const char* const lines[], int count, int yOffset = 0, int xOffset = 0) {
  StickCP2.Display.setTextColor(BUDDY_BROWN, BLACK);
  StickCP2.Display.setTextSize(1);
  int lineH = 12;
  int totalH = count * lineH;
  int startY = (HUD_Y / 2) - (totalH / 2) + yOffset;
  for (int i = 0; i < count; i++) {
    int strW = strlen(lines[i]) * 6;
    int startX = (W - strW) / 2 + xOffset;
    StickCP2.Display.setCursor(startX, startY + i * lineH);
    StickCP2.Display.print(lines[i]);
  }
}



// ─── SLEEP ───  ~12s cycle, 6 poses (curled loaf, breathing, twitching tail)
static void doSleep(uint32_t t) {
  static const char* const LOAF[5]     = { "            ", "            ", "   .-..-.   ", "  ( -.- )   ", "  `------`~ " };
  static const char* const BREATHE[5]  = { "            ", "            ", "   .-..-.   ", "  ( -.- )_  ", " `~------'~ " };
  static const char* const CURL[5]     = { "            ", "            ", "   .-/\\.    ", "  ( -.- ) ", "  `~~~~~~`  " };
  static const char* const CURL_TW[5]  = { "            ", "            ", "   .-/\\.    ", "  ( -.- ) ", "  `~~~~~~`~ " };
  static const char* const PURR[5]     = { "            ", "            ", "   .-..-.   ", "  ( u.u )   ", " `~------'~ " };
  static const char* const DREAM[5]    = { "            ", "            ", "   .-..-.   ", "  ( o.o )   ", "  `------`  " };

  const char* const* P[6] = { LOAF, BREATHE, LOAF, PURR, CURL, CURL_TW };
  static const uint8_t SEQ[] = {0,1,0,1,0,1,3,3,0,1,4,5,4,5,4,5,2,2,0,1,0,1,5,5,4,4};
  uint8_t beat = (t / 5) % sizeof(SEQ);
  drawFrame(P[SEQ[beat]], 5);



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

// ─── IDLE ───  ~16s cycle, 10 poses (sassy micro-actions)
static void doIdle(uint32_t t) {
  static const char* const REST[5]    = { "            ", "   /\\_/\\    ", "  ( o   o ) ", "  (  w   )  ", "  (\")_(\")   " };
  static const char* const LOOK_L[5]  = { "            ", "   /\\_/\\    ", "  (o    o ) ", "  (  w   )  ", "  (\")_(\")   " };
  static const char* const LOOK_R[5]  = { "            ", "   /\\_/\\    ", "  ( o    o) ", "  (  w   )  ", "  (\")_(\")   " };
  static const char* const BLINK[5]   = { "            ", "   /\\_/\\    ", "  ( -   - ) ", "  (  w   )  ", "  (\")_(\")   " };
  static const char* const SLOW_BL[5] = { "            ", "   /\\-/\\    ", "  ( _   _ ) ", "  (  w   )  ", "  (\")_(\")   " };
  static const char* const EAR_L[5]   = { "            ", "   <\\_/\\    ", "  ( o   o ) ", "  (  w   )  ", "  (\")_(\")   " };
  static const char* const EAR_R[5]   = { "            ", "   /\\_/>    ", "  ( o   o ) ", "  (  w   )  ", "  (\")_(\")   " };
  static const char* const TAIL_L[5]  = { "            ", "   /\\_/\\    ", "  ( o   o ) ", "  (  w   )  ", "  (\")_(\")~  " };
  static const char* const TAIL_R[5]  = { "            ", "   /\\_/\\    ", "  ( o   o ) ", "  (  w   )  ", " ~(\")_(\")   " };
  static const char* const GROOM[5]   = { "            ", "   /\\_/\\    ", "  ( ^   ^ ) ", "  (  P   )  ", "  (\")_(\")   " };

  const char* const* P[10] = { REST, LOOK_L, LOOK_R, BLINK, SLOW_BL, EAR_L, EAR_R, TAIL_L, TAIL_R, GROOM };
  static const uint8_t SEQ[] = {
    0,0,0,3,0,1,0,2,0,
    7,8,7,8,7,
    0,5,0,6,0,
    4,4,0,
    9,9,9,0,
    0,3,0,
    8,7,8,7,
    0,0,4,0
  };
  uint8_t beat = (t / 5) % sizeof(SEQ);
  drawFrame(P[SEQ[beat]], 5);
}

void catRender(PetState state, uint32_t t) {
  switch(state) {
    case STATE_SLEEP:     doSleep(t);     break;
    case STATE_IDLE:      doIdle(t);      break;
    default:              doIdle(t);      break;
  }
  StickCP2.Display.setTextSize(1.5);
  StickCP2.Display.setTextColor(0xFFFF, BLACK);
  StickCP2.Display.setCursor(8, HUD_Y - 30);
  StickCP2.Display.print("Cat");
}
