# ESP32-Desk-Display-V1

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
2. You'll need the correct driver for the M5STick to work, which is provided in the repo (CH9102EVT is the name of the driver), or you could go directly to the provider's website: [[https://wch-ic.com/downloads/CH9102EVT_ZIP.html](https://wch-ic.com/downloads/CH9102EVT_ZIP.html) ](https://www.wch.cn/products/CH9102.html)
3. Clone or download this repo
4. Connect the M5StickC Plus2 via USB-C
5. Navigate to the PlatformIO extension --> Devices tab, and check if the USB connection shows up under the tab.
<img width="1209" height="707" alt="Devices-Screenshot" src="https://github.com/user-attachments/assets/4c950543-0a6c-4b17-ba3c-c11b092c564f" />
6. In the projects tab of PlatformIO, add an existing folder, which should be named 'desk-buddy-v1-main' in your files. Once added, click the 'Open' button to add to your IDE.
<img width="1156" height="651" alt="Projects-Folder-Screenshot" src="https://github.com/user-attachments/assets/327b5496-05d1-47f1-ab4b-9c6d4e04dac1" />
7. Wait for PlatformIO to finish any updates after opening your folder. After it completes, in the bottom left of your IDE, there should be controls. The checkmark (Platformio: Build), allows you to upload your code to the device.
<img width="948" height="1059" alt="Build-Screenshot" src="https://github.com/user-attachments/assets/de2d2e9a-44b8-4906-8737-b3dd116f8db7" />
8. Give the code a moment to compile. The success image should look like this in your terminal in the screenshot. You should see the pets on your device now, and be able to cycle through the settings with the controls.
<img width="1152" height="244" alt="Screenshot 2026-12-15 235526" src="https://github.com/user-attachments/assets/e660e308-d807-468a-bd32-351dafbb1a77" />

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
