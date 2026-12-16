# desk-buddy-v1

This is the first version of a personal project. I may come back later to improve upon it later on when I've gained more skill, hence the title "v1". 

A physical desk companion built on an M5StickC Plus2 that lives on your desk. Cycle through four animated pets, change their state with a button press, and watch their personalized mood bars update on screen.

Inspired by [claude-desktop-buddy](https://github.com/anthropics/claude-desktop-buddy).

---

## Hardware

| Item | Notes |
|---|---|
| M5StickC Plus2 | The ESP32 device |
| USB-C cable | For flashing firmware (must be a data cable, not charge-only) |

---

## Features

- Four animated ASCII pets: duck, shark, cat, and octopus
- Two mood states per pet: sleeping, and simply idling
- Static mood, hunger, level, personality, and energy labels a the bottom half of the screen
- Hold A to cycle through pets
- Press B to cycle through mood states

---

## Setup

### Firmware

1. Install [VS Code](https://code.visualstudio.com) and the [PlatformIO extension](https://platformio.org)
2. You'll need the correct driver for the M5STick to work, which is provided in the repo, or you could go directly to the provider's website: [https://wch-ic.com/downloads/CH9102EVT_ZIP.html](https://wch-ic.com/downloads/CH9102EVT_ZIP.html) 
3. Clone or download this repo and open the folder in VS Code
4. Connect the M5StickC Plus2 via USB-C
5. In `platformio.ini`, confirm the config matches your device:
```ini
[env:m5stick-c]
platform = espressif32
board = m5stick-c
framework = arduino
lib_deps =
    m5stack/M5StickCPlus2
lib_ignore =
    DFRobot_GP8XXX
```
5. Click the **Upload** arrow in the VS Code bottom toolbar

---

## Controls

| Button | Action |
|---|---|
| Hold A (middle M5 button) | Cycle to next pet |
| Press B (top right) | Cycle to next mood state |

---

## Mood States

| State | Description |
|---|---|
| sleeping | Zzz animations, totally still |
| idle | Default idle animations |

---

## Pets

| Pet | Introduction |
|---|---|
| Duck | A sociable pet, the default. 🦆|
| Shark | Not as mean-tempered as most assume, when observed. 🦈|
| Cat | Sleepy, playful creature 😼|
| Octopus | Zero thoughts, floating aimlessly 🐙|


---

## Credits

Inspired by [claude-desktop-buddy](https://github.com/anthropics/claude-desktop-buddy) by Felix Rieseberg at Anthropic.
