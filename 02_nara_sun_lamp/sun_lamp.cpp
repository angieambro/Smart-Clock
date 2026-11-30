#include "sun_lamp.h"

namespace sunlamp {

namespace {

// Cached PWM state so analogWrite() only runs when a channel changes
uint8_t curR = 255;
uint8_t curG = 255;
uint8_t curB = 255;

// Gamma correction for smooth perceptual LED fading
uint8_t smoothLevel(uint8_t level) {
  return static_cast<uint8_t>((static_cast<uint16_t>(level) * level) / 255);
}

void setRGB(uint8_t r, uint8_t g, uint8_t b) {
  if (r != curR) {
    curR = r;
    analogWrite(RED_PIN, smoothLevel(r));
  }
  if (g != curG) {
    curG = g;
    analogWrite(GREEN_PIN, smoothLevel(g));
  }
  if (b != curB) {
    curB = b;
    analogWrite(BLUE_PIN, smoothLevel(b));
  }
}

}  // namespace

void begin() {
  pinMode(RED_PIN, OUTPUT);
  pinMode(GREEN_PIN, OUTPUT);
  pinMode(BLUE_PIN, OUTPUT);
  setRGB(0, 0, 0);
  SerialUSB.println("Sunlamp (Temp/Alarm LEDs): ready on D3/D4/D5");
}

void update(float tempC, bool alarmActive) {
  // 1. Alarm active: smooth ripple wave across Red -> Green -> Blue
  if (alarmActive) {
    const uint32_t halfCycle = ALARM_WAVE_MS / 2;
    const uint32_t t = millis() % ALARM_WAVE_MS;

    auto wave = [&](uint32_t delayMs) -> uint8_t {
      const uint32_t p = (t + ALARM_WAVE_MS - delayMs) % ALARM_WAVE_MS;
      const uint32_t tri = (p < halfCycle) ? p : (ALARM_WAVE_MS - p);
      return static_cast<uint8_t>((tri * MAX_BRIGHTNESS) / halfCycle);
    };

    setRGB(wave(0), wave(ALARM_WAVE_MS / 3), wave((2 * ALARM_WAVE_MS) / 3));
    return;
  }

  // 2. Sensor not ready / invalid reading: turn all banks off
  if (isnan(tempC)) {
    setRGB(0, 0, 0);
    return;
  }

  // 3. Normal mode: indicate room temperature range
  if (tempC < COLD_MAX_C) {
    setRGB(0, 0, MAX_BRIGHTNESS);  // Cold -> Blue (D5)
  } else if (tempC >= HOT_MIN_C) {
    setRGB(MAX_BRIGHTNESS, 0, 0);  // Hot -> Red (D3)
  } else {
    setRGB(0, MAX_BRIGHTNESS, 0);  // Warm / Room temp -> Green (D4)
  }
}

}  // namespace sunlamp
