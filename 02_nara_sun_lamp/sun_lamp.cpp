#include "sun_lamp.h"

namespace sunlamp {

namespace {

// Last levels written to each bank, so analogWrite() only runs on a change
uint8_t curR = 0;
uint8_t curG = 0;
uint8_t curB = 0;

// True when the pins may no longer match curR/curG/curB (at startup, and
// after the alert module has used the LEDs). Forces a full rewrite.
bool needsRedraw = true;

void setRGB(uint8_t r, uint8_t g, uint8_t b) {
  if (needsRedraw || r != curR) {V
    analogWrite(RED_PIN, r);
  }
  if (needsRedraw || g != curG) {
    curG = g;
    analogWrite(GREEN_PIN, g);
  }
  if (needsRedraw || b != curB) {
    curB = b;
    analogWrite(BLUE_PIN, b);
  }
  needsRedraw = false;
}

}  // namespace

void begin() {
  pinMode(RED_PIN, OUTPUT);
  pinMode(GREEN_PIN, OUTPUT);
  pinMode(BLUE_PIN, OUTPUT);
  needsRedraw = true;
  setRGB(0, 0, 0);
  SerialUSB.println("Sun lamp (temperature colours): ready on D3/D4/D5");
}

void update(float tempC, bool alertLedsActive) {
  // 1. An alert is using the LEDs: do not touch them, redraw when it ends
  if (alertLedsActive) {
    needsRedraw = true;
    return;
  }

  // 2. Sensor not ready / invalid reading: turn all banks off
  if (isnan(tempC)) {
    setRGB(0, 0, 0);
    return;
  }

  // 3. Normal mode: indicate the room temperature range
  if (tempC < COLD_MAX_C) {
    setRGB(0, 0, MAX_BRIGHTNESS);  // Cold -> Blue (D5)
  } else if (tempC >= HOT_MIN_C) {
    setRGB(MAX_BRIGHTNESS, 0, 0);  // Hot -> Red (D3)
  } else {
    setRGB(0, MAX_BRIGHTNESS, 0);  // Room temperature -> Green (D4)
  }
}

}  // namespace sunlamp
