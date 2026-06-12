#include "M5StickCPlus2.h"
#include "buddies/duck.h"
#include "buddies/shark.h"
#include "buddies/cat.h"
#include "buddies/octopus.h"
#include "common.h"
#include "hud.h"


uint32_t t = 0;
uint32_t lastFrame = 0;

// Pet selection, enums in hud.h
Pet currentPet = PET_DUCK;
PetState currentState = STATE_IDLE;

// Button hold tracking for BtnA (switch pet)
uint32_t btnAHeldSince = 0;
bool btnALongHandled = false;

void renderCurrentPet() { 
  switch (currentPet) {
    case PET_DUCK:    duckRender(currentState, t);    break;
    case PET_SHARK:   sharkRender(currentState, t);   break;
    case PET_CAT:     catRender(currentState, t);     break;
    case PET_OCTOPUS: octopusRender(currentState, t); break;
    default: break;
  }
}


void setup() {
  auto cfg = M5.config();
  StickCP2.begin(cfg);
  StickCP2.Display.setRotation(0);
  StickCP2.Display.fillScreen(BLACK);

  // Set RTC — remove after confirmed working
  m5::rtc_date_t date;
  date.weekDay = 4;
  date.date = 5;
  date.month = 6;
  date.year = 2026;
  StickCP2.Rtc.setDate(date);
}

void loop() {
  StickCP2.update();

  // Hold A — cycle pets
  if (StickCP2.BtnA.isPressed()) {
    if (btnAHeldSince == 0) btnAHeldSince = millis();
    if (!btnALongHandled && millis() - btnAHeldSince > 800) {
      btnALongHandled = true;
      currentPet = (Pet)((currentPet + 1) % PET_COUNT);
      StickCP2.Display.fillScreen(BLACK);
    }
  } else {
    btnAHeldSince = 0;
    btnALongHandled = false;
  }

  // Press B — cycle states
  if (StickCP2.BtnB.wasPressed()) {
    currentState = (PetState)((currentState + 1) % STATE_COUNT);
    StickCP2.Display.fillScreen(BLACK);
  }

  // Render at 200ms intervals
  uint32_t now = millis();
  if (now - lastFrame >= 200) {
    lastFrame = now;
    renderCurrentPet();
    renderHUD(currentState);
    t++;
  }

  delay(16);
}