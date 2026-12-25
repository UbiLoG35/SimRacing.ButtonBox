# Firmware

ATmega32U4 @ 16 MHz, Arduino Leonardo / Pro Micro core. Pins follow `docs/schematic-design.md`.

## What it does now

- **USB gamepad** (one HID device, 27 buttons + 1 hat switch):

| Gamepad | Source |
|---|---|
| Button 1–20 | SW1–SW20 |
| Button 21, 22 | Encoder 1 / 2 push |
| Button 23 | D-pad center (TSSJ-5) |
| Hat switch (D-pad) | TSSJ-5 up/down/left/right, diagonals included |
| Button 24 / 25 | Encoder 1 CW / CCW (one ~30 ms pulse per detent) |
| Button 26 / 27 | Encoder 2 CW / CCW |

- **COM port** (USB CDC, opened at 115200). The SimHub LED part is the next step.

Settings (pins, key map, encoder direction, pulse timing, debounce) are in `ButtonBox/config.h`.
If an encoder skips every other click, set `ENC_STEPS_PER_DETENT` to 2 in `ButtonBox.ino`.

## Build

Arduino IDE 1.8.x (SimHub's tools use 1.8.x):

1. Install the **Joystick** library by Matthew Heironimus: download https://github.com/MHeironimus/ArduinoJoystickLibrary as ZIP, then Sketch → Include Library → Add .ZIP Library.
2. Board: **Arduino Leonardo** (or SparkFun Pro Micro 5 V/16 MHz).
3. Open `ButtonBox/ButtonBox.ino`, Upload.

Current size: ~11 KB flash of 28 KB, 706 B RAM of 2.5 KB.

## Bootloader (first time, over ISP)

Flash the Leonardo/Caterina bootloader once through the 2x3 ISP header (Arduino as ISP or Pololu USB AVR Programmer v2.1): Tools → Board: Arduino Leonardo → Tools → Programmer → Burn Bootloader. After that, uploads go over USB.
