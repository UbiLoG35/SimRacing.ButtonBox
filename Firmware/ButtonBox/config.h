// SimRacing Button Box - pin and mapping configuration
// Matches docs/schematic-design.md (pin table, section 5 and matrix, section 6).
#pragma once
#include <Arduino.h>

// ---------------------------------------------------------------------------
// Button matrix: 6 rows x 5 columns, COL2ROW diodes.
// Rows are driven LOW one at a time, columns are inputs with pull-ups.
// ---------------------------------------------------------------------------
static const uint8_t MATRIX_ROWS = 6;
static const uint8_t MATRIX_COLS = 5;

// Leonardo / Pro Micro pin numbers
static const uint8_t ROW_PINS[MATRIX_ROWS] = {
  23, // ROW0 = PF0 (A5)
  22, // ROW1 = PF1 (A4)
  21, // ROW2 = PF4 (A3)
  20, // ROW3 = PF5 (A2)
  19, // ROW4 = PF6 (A1)
  18, // ROW5 = PF7 (A0)
};

static const uint8_t COL_PINS[MATRIX_COLS] = {
  8,  // COL0 = PB4
  9,  // COL1 = PB5
  10, // COL2 = PB6
  6,  // COL3 = PD7
  5,  // COL4 = PC6
};

// What each matrix position does.
//  1..32  -> gamepad button number
//  0      -> unused position
//  DPAD_x -> part of the hat switch (D-pad)
enum : uint8_t {
  KEY_NONE   = 0,
  DPAD_UP    = 0xF1,
  DPAD_DOWN  = 0xF2,
  DPAD_LEFT  = 0xF3,
  DPAD_RIGHT = 0xF4,
};

static const uint8_t KEYMAP[MATRIX_ROWS][MATRIX_COLS] = {
  //  COL0       COL1       COL2       COL3        COL4
  {   1,         2,         3,         4,          5          }, // ROW0: SW1..SW5
  {   6,         7,         8,         9,          10         }, // ROW1: SW6..SW10
  {   11,        12,        13,        14,         15         }, // ROW2: SW11..SW15
  {   16,        17,        18,        19,         20         }, // ROW3: SW16..SW20
  {   21,        22,        KEY_NONE,  KEY_NONE,   KEY_NONE   }, // ROW4: ENC1_SW, ENC2_SW
  {   DPAD_UP,   DPAD_DOWN, DPAD_LEFT, DPAD_RIGHT, 23         }, // ROW5: D-pad + center
};

// ---------------------------------------------------------------------------
// Rotary encoders (all on external interrupt pins INT0..INT3)
// ---------------------------------------------------------------------------
static const uint8_t ENCODER_COUNT = 2;
static const uint8_t ENC_PIN_A[ENCODER_COUNT] = { 2, 1 }; // ENC1_A = PD1 (INT1), ENC2_A = PD3 (INT3)
static const uint8_t ENC_PIN_B[ENCODER_COUNT] = { 3, 0 }; // ENC1_B = PD0 (INT0), ENC2_B = PD2 (INT2)

// Each detent produces a short press on one of these gamepad buttons.
static const uint8_t ENC_BUTTON_CW[ENCODER_COUNT]  = { 24, 26 };
static const uint8_t ENC_BUTTON_CCW[ENCODER_COUNT] = { 25, 27 };

// Set to true if an encoder counts the wrong way round.
static const bool ENC_REVERSE[ENCODER_COUNT] = { false, false };

// Encoder pulse timing: button held for PULSE_ON_MS, then released for
// PULSE_OFF_MS before the next queued detent. Games poll at 60+ Hz, so
// ~30 ms keeps every detent visible.
static const uint16_t ENC_PULSE_ON_MS  = 30;
static const uint16_t ENC_PULSE_OFF_MS = 20;

// ---------------------------------------------------------------------------
// General
// ---------------------------------------------------------------------------
static const uint8_t  GAMEPAD_BUTTON_COUNT = 27;
static const uint8_t  DEBOUNCE_MS          = 5;
static const uint8_t  LED_DATA_PIN         = 13; // PC7, used by the LED part
static const uint8_t  LED_COUNT            = 84;
