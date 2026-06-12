#include "buddy.h"


static void drawFrame(const char* const lines[], int count, int yOffset = 0) {
  StickCP2.Display.setTextColor(BUDDY_BLUE, BLACK);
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


// ─── SLEEP ───  ~12s cycle, 6 poses
static void doSleep(uint32_t t) {
  static const char* const CURL[5]    = { "            ", "            ", "   .----.   ", "  ( -- -- ) ", "  (~~zz~~)  " };
  static const char* const BREATHE[5] = { "            ", "   .----.   ", "  ( -- -- ) ", "  (______)  ", "  ~~~~~~~~  " };
  static const char* const DEEP[5]    = { "            ", "   .----.   ", "  ( __ __ ) ", "  (______)  ", "  ~~~~~~~~  " };
  static const char* const DRIFT_L[5] = { "            ", "  .----.    ", " ( -- -- )  ", " (______)   ", " ~/~/~/~/   " };
  static const char* const DRIFT_R[5] = { "            ", "    .----.  ", "   ( -- -- )", "   (______) ", "   /~/~/~/~ " };
  static const char* const SNORE[5]   = { "            ", "   .----.   ", "  ( oO oO ) ", "  (__o___)  ", "  ~~~~~~~~  " };

  const char* const* P[6] = { CURL, BREATHE, DEEP, DRIFT_L, DRIFT_R, SNORE };
  static const uint8_t SEQ[] = {
    0,0,1,1,0,0,2,2,
    1,1,0,0,
    3,3,4,4,3,4,
    1,1,2,2,
    0,5,1,1
  };
  uint8_t beat = (t / 5) % sizeof(SEQ);
  drawFrame(P[SEQ[beat]], 5, 0);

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

// ─── IDLE ───  ~14s cycle, 10 poses
static void doIdle(uint32_t t) {
  static const char* const REST[5]    = { "            ", "   .----.   ", "  ( o  o )  ", "  (______)  ", "  /\\/\\/\\/\\  " };
  static const char* const WAVE_A[5]  = { "            ", "   .----.   ", "  ( o  o )  ", "  (______)  ", "  \\/\\/\\/\\/  " };
  static const char* const LOOK_L[5]  = { "            ", "   .----.   ", "  (o   o )  ", "  (______)  ", "  /\\/\\/\\/\\  " };
  static const char* const LOOK_R[5]  = { "            ", "   .----.   ", "  ( o   o)  ", "  (______)  ", "  \\/\\/\\/\\/  " };
  static const char* const BLINK[5]   = { "            ", "   .----.   ", "  ( -  - )  ", "  (______)  ", "  /\\/\\/\\/\\  " };
  static const char* const CURL_T[5]  = { "            ", "   .----.   ", "  ( o  o )  ", "  (______)  ", "  /)/\\/\\(\\  " };
  static const char* const WIGGLE[5]  = { "            ", "   .----.   ", "  ( ^  ^ )  ", "  (______)  ", "  )(/\\/\\)(  " };
  static const char* const FLOAT_U[5] = { "   .----.   ", "  ( o  o )  ", "  (______)  ", "  /\\/\\/\\/\\  ", "            " };
  static const char* const GRIN[5]    = { "            ", "   .----.   ", "  ( ^  ^ )  ", "  (\\__/\\)  ", "  /\\/\\/\\/\\  " };
  static const char* const STRETCH[5] = { "            ", "  /.----.\\  ", " /( o  o )\\ ", " \\(______)/ ", " //\\/\\/\\/\\\\" };

  const char* const* P[10] = { REST, WAVE_A, LOOK_L, LOOK_R, BLINK, CURL_T, WIGGLE, FLOAT_U, GRIN, STRETCH };
  static const uint8_t SEQ[] = {
    0,1,0,1,0,2,1,3,
    0,1,4,0,
    5,6,5,6,
    0,1,0,4,1,0,
    7,7,0,1,
    8,8,0,1,
    9,9,0,1
  };
  uint8_t beat = (t / 5) % sizeof(SEQ);
  drawFrame(P[SEQ[beat]], 5, 0);
}

void octopusRender(PetState state, uint32_t t) {
  switch(state) {
    case STATE_SLEEP:     doSleep(t);     break;
    case STATE_IDLE:      doIdle(t);      break;
    default:              doIdle(t);      break;
  }
  StickCP2.Display.setTextSize(1.5);
  StickCP2.Display.setTextColor(0xFFFF, BLACK);
  StickCP2.Display.setCursor(8, HUD_Y - 30);
  StickCP2.Display.print("Octopus");
}