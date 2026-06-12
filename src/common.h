#pragma once
#include <cstdint>
#include <iostream>

enum Pet { PET_DUCK, PET_SHARK, PET_CAT, PET_OCTOPUS, PET_COUNT };

// Shared state enum used across all pets
enum PetState {
  STATE_SLEEP,
  STATE_IDLE,
  STATE_COUNT
};

// Human readable state names
inline const char* stateName(PetState state) {
  switch (state) {
    case STATE_SLEEP:     return "sleep";
    case STATE_IDLE:      return "idle";
    default:              return "???";
  }
}

// Energy bar level 1-5 based on state
inline uint8_t energyLevel(PetState state) {
  switch (state) {
    case STATE_SLEEP:     return 1;
    case STATE_IDLE:      return 2;
    default:              return 1;
  }
}

inline uint8_t hungerLevel(PetState state) {
  switch (state) {
    case STATE_SLEEP:     return 0;
    case STATE_IDLE:      return 3;
    default:              return 1;
  }
}


inline uint8_t healthLevel(PetState state) {
  switch (state) {
    case STATE_SLEEP:     return 4;
    case STATE_IDLE:      return 4;
    default:              return 4;
  }
}

// Pet Levels

extern Pet currentPet;  // reference to the global defined in main.cpp

inline uint8_t PetLevel(PetState state) {
  // Different hunger levels per pet based on currentPet
  switch (currentPet) {
    case PET_DUCK:
      if (state == STATE_IDLE) return 1;
      if (state == STATE_SLEEP) return 0;
      break;
    case PET_SHARK:
      if (state == STATE_IDLE) return 5;
      if (state == STATE_SLEEP) return 3;
      break;
    case PET_CAT:
      if (state == STATE_IDLE) return 2;
      if (state == STATE_SLEEP) return 1;
      break;
    case PET_OCTOPUS:
      if (state == STATE_IDLE) return 3;
      if (state == STATE_SLEEP) return 2;
      break;
  }
  return 0;
}

inline uint8_t SociableLevel(PetState state) {
  // Different hunger levels per pet based on currentPet
  switch (currentPet) {
    case PET_DUCK:  return 0;
      break;
    case PET_SHARK:
      if (state == STATE_IDLE) return 5;
      if (state == STATE_SLEEP) return 3;
      break;
    case PET_CAT:
      if (state == STATE_IDLE) return 2;
      if (state == STATE_SLEEP) return 1;
      break;
    case PET_OCTOPUS:
      if (state == STATE_IDLE) return 3;
      if (state == STATE_SLEEP) return 2;
      break;
  }
  return 0;
}


inline const char* stateSocial(PetState state) {
  switch (currentPet) {
    case PET_DUCK:         return "happy";
    case PET_SHARK:        return "solitary";
    case PET_CAT:          return "playful";
    case PET_OCTOPUS:      return "curious";
    default:               return "???";
  }
}