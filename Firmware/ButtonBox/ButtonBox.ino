// SimRacing Button Box firmware - inputs part
// MCU: ATmega32U4 @ 16 MHz (Arduino Leonardo / Pro Micro core)
//
// The board shows up on the PC as:
//   - a USB gamepad: 20 buttons, 2 encoder pushes, D-pad (hat) + center,
//     2 encoders as CW/CCW button pulses
//   - a COM port (USB CDC), which the SimHub LED part will use
//
// Library: Joystick by Matthew Heironimus
//   https://github.com/MHeironimus/ArduinoJoystickLibrary

#include <Joystick.h>
#include "config.h"

Joystick_ Joystick(JOYSTICK_DEFAULT_REPORT_ID, JOYSTICK_TYPE_GAMEPAD,
                   GAMEPAD_BUTTON_COUNT, 1,      // buttons, hat switches
                   false, false, false,          // X, Y, Z
                   false, false, false,          // Rx, Ry, Rz
                   false, false,                 // rudder, throttle
                   false, false, false);         // accelerator, brake, steering

// ---------------------------------------------------------------------------
// Matrix scanning with per-key debounce
// ---------------------------------------------------------------------------
static bool     keyState[MATRIX_ROWS][MATRIX_COLS];   // debounced state
static uint8_t  keyTimer[MATRIX_ROWS][MATRIX_COLS];   // ms since raw state changed
static bool     reportDirty = true;

static void matrixBegin() {
  for (uint8_t r = 0; r < MATRIX_ROWS; r++) {
    pinMode(ROW_PINS[r], INPUT);          // hi-Z when not scanned
  }
  for (uint8_t c = 0; c < MATRIX_COLS; c++) {
    pinMode(COL_PINS[c], INPUT_PULLUP);
  }
}

static void applyKey(uint8_t code, bool pressed);

// Called once per millisecond.
static void matrixScan() {
  for (uint8_t r = 0; r < MATRIX_ROWS; r++) {
    pinMode(ROW_PINS[r], OUTPUT);
    digitalWrite(ROW_PINS[r], LOW);
    delayMicroseconds(5);                 // let the column lines settle

    for (uint8_t c = 0; c < MATRIX_COLS; c++) {
      bool raw = (digitalRead(COL_PINS[c]) == LOW);
      if (raw == keyState[r][c]) {
        keyTimer[r][c] = 0;
      } else if (++keyTimer[r][c] >= DEBOUNCE_MS) {
        keyState[r][c] = raw;
        keyTimer[r][c] = 0;
        applyKey(KEYMAP[r][c], raw);
      }
    }

    pinMode(ROW_PINS[r], INPUT);
  }
}

// ---------------------------------------------------------------------------
// D-pad (hat switch)
// ---------------------------------------------------------------------------
static bool dpadUp, dpadDown, dpadLeft, dpadRight;

static int16_t dpadAngle() {
  // Opposite directions cancel out.
  int8_t y = (dpadUp ? 1 : 0) - (dpadDown ? 1 : 0);
  int8_t x = (dpadRight ? 1 : 0) - (dpadLeft ? 1 : 0);
  if (x == 0 && y == 0) return JOYSTICK_HATSWITCH_RELEASE;
  if (x == 0)  return y > 0 ? 0 : 180;
  if (y == 0)  return x > 0 ? 90 : 270;
  if (y > 0)   return x > 0 ? 45 : 315;
  return x > 0 ? 135 : 225;
}

static void applyKey(uint8_t code, bool pressed) {
  switch (code) {
    case KEY_NONE:   return;
    case DPAD_UP:    dpadUp = pressed;    break;
    case DPAD_DOWN:  dpadDown = pressed;  break;
    case DPAD_LEFT:  dpadLeft = pressed;  break;
    case DPAD_RIGHT: dpadRight = pressed; break;
    default:
      Joystick.setButton(code - 1, pressed);
      break;
  }
  if (code >= DPAD_UP && code <= DPAD_RIGHT) {
    Joystick.setHatSwitch(0, dpadAngle());
  }
  reportDirty = true;
}

// ---------------------------------------------------------------------------
// Rotary encoders (interrupt driven quadrature decoder)
// ---------------------------------------------------------------------------
// Transitions per detent: 4 for PEC11 / most EC11 (one full cycle per click).
// Use 2 for encoders that make half a cycle per click.
static const int8_t ENC_STEPS_PER_DETENT = 4;

// Index = (previous AB << 2) | current AB. Invalid transitions give 0.
static const int8_t QUAD_TABLE[16] = {
   0, -1,  1,  0,
   1,  0,  0, -1,
  -1,  0,  0,  1,
   0,  1, -1,  0,
};

static volatile uint8_t encPrev[ENCODER_COUNT];
static volatile int8_t  encAccum[ENCODER_COUNT];
static volatile int8_t  encDetents[ENCODER_COUNT];   // pending detents (+CW / -CCW)

static inline uint8_t encRead(uint8_t i) {
  return (digitalRead(ENC_PIN_A[i]) ? 2 : 0) | (digitalRead(ENC_PIN_B[i]) ? 1 : 0);
}

static void encUpdate(uint8_t i) {
  uint8_t now = encRead(i);
  encAccum[i] += QUAD_TABLE[(encPrev[i] << 2) | now];
  encPrev[i] = now;
  if (encAccum[i] >= ENC_STEPS_PER_DETENT) {
    encAccum[i] = 0;
    if (encDetents[i] < 100) encDetents[i]++;
  } else if (encAccum[i] <= -ENC_STEPS_PER_DETENT) {
    encAccum[i] = 0;
    if (encDetents[i] > -100) encDetents[i]--;
  }
}

static void isrEnc0() { encUpdate(0); }
static void isrEnc1() { encUpdate(1); }

static void encodersBegin() {
  for (uint8_t i = 0; i < ENCODER_COUNT; i++) {
    pinMode(ENC_PIN_A[i], INPUT_PULLUP);
    pinMode(ENC_PIN_B[i], INPUT_PULLUP);
    encPrev[i] = encRead(i);
  }
  attachInterrupt(digitalPinToInterrupt(ENC_PIN_A[0]), isrEnc0, CHANGE);
  attachInterrupt(digitalPinToInterrupt(ENC_PIN_B[0]), isrEnc0, CHANGE);
  attachInterrupt(digitalPinToInterrupt(ENC_PIN_A[1]), isrEnc1, CHANGE);
  attachInterrupt(digitalPinToInterrupt(ENC_PIN_B[1]), isrEnc1, CHANGE);
}

// Turns queued detents into button pulses, one at a time.
static uint8_t  pulseButton[ENCODER_COUNT];   // 0 = idle
static bool     pulseOn[ENCODER_COUNT];
static uint32_t pulseSince[ENCODER_COUNT];

static void encodersTask(uint32_t now) {
  for (uint8_t i = 0; i < ENCODER_COUNT; i++) {
    if (pulseButton[i] != 0) {
      uint32_t held = now - pulseSince[i];
      if (pulseOn[i] && held >= ENC_PULSE_ON_MS) {
        Joystick.setButton(pulseButton[i] - 1, false);
        pulseOn[i] = false;
        pulseSince[i] = now;
        reportDirty = true;
      } else if (!pulseOn[i] && held >= ENC_PULSE_OFF_MS) {
        pulseButton[i] = 0;
      }
      continue;
    }

    noInterrupts();
    int8_t pending = encDetents[i];
    if (pending > 0) encDetents[i]--;
    else if (pending < 0) encDetents[i]++;
    interrupts();
    if (pending == 0) continue;

    bool cw = (pending > 0) != ENC_REVERSE[i];
    pulseButton[i] = cw ? ENC_BUTTON_CW[i] : ENC_BUTTON_CCW[i];
    pulseOn[i] = true;
    pulseSince[i] = now;
    Joystick.setButton(pulseButton[i] - 1, true);
    reportDirty = true;
  }
}

// ---------------------------------------------------------------------------
// Main
// ---------------------------------------------------------------------------
void setup() {
  matrixBegin();
  encodersBegin();
  Joystick.begin(false);                  // we call sendState() ourselves
  Joystick.setHatSwitch(0, JOYSTICK_HATSWITCH_RELEASE);
  Serial.begin(115200);                   // COM port for SimHub (LED part)
}

void loop() {
  static uint32_t lastScan = 0;
  uint32_t now = millis();

  if (now != lastScan) {                  // 1 kHz scan
    lastScan = now;
    matrixScan();
    encodersTask(now);
  }

  if (reportDirty) {
    reportDirty = false;
    Joystick.sendState();
  }

  // TODO: SimHub LED protocol on Serial (next step)
}
