#include "alert_leds.h"

#include <Arduino.h>

namespace {
// 9 LEDs arranged into 3 PWM colour banks on Arduino Due (matching sun_lamp.h)
constexpr uint8_t RED_BANK_PIN   = 3;  // D3: 3x Red LEDs
constexpr uint8_t GREEN_BANK_PIN = 4;  // D4: 3x Green LEDs
constexpr uint8_t BLUE_BANK_PIN  = 5;  // D5: 3x Blue LEDs
constexpr uint8_t COLOR_PINS[3]  = {RED_BANK_PIN, GREEN_BANK_PIN, BLUE_BANK_PIN};

// Environmental alert thresholds with hysteresis (aligned with core_logic.cpp)
constexpr float TEMP_HIGH_ON  = 35.0f;  // Extreme heat warning ON at >= 35.0 C
constexpr float TEMP_HIGH_OFF = 33.5f;  // Extreme heat warning OFF at <= 33.5 C

constexpr float HUM_HIGH_ON   = 70.0f;  // High humidity warning ON at >= 70.0 %
constexpr float HUM_HIGH_OFF  = 65.0f;  // High humidity warning OFF at <= 65.0 %

// Non-blocking blink intervals (ms)
constexpr uint32_t FAST_BLINK_MS = 150;
constexpr uint32_t SLOW_BLINK_MS = 600;

bool tempWarningActive = false;
bool humWarningActive = false;
bool wasAlertActive = false;

uint32_t lastBlinkAt = 0;
bool ledToggleState = false;
uint8_t chaseIndex = 0;

void turnOffAllBanks() {
  for (const uint8_t pin : COLOR_PINS) {
    analogWrite(pin, 0);
  }
}

void checkEnvironment(const SystemState& state) {
  if (!state.dhtReady) {
    tempWarningActive = false;
    humWarningActive = false;
    return;
  }

  if (!isnan(state.temperatureC)) {
    if (state.temperatureC >= TEMP_HIGH_ON) {
      tempWarningActive = true;
    } else if (state.temperatureC <= TEMP_HIGH_OFF) {
      tempWarningActive = false;
    }
  }

  if (!isnan(state.humidityPercent)) {
    if (state.humidityPercent >= HUM_HIGH_ON) {
      humWarningActive = true;
    } else if (state.humidityPercent <= HUM_HIGH_OFF) {
      humWarningActive = false;
    }
  }
}
}  // namespace

void initAlertLeds() {
  for (const uint8_t pin : COLOR_PINS) {
    pinMode(pin, OUTPUT);
    analogWrite(pin, 0);
  }
}

void updateAlertLeds(const SystemState& state) {
  const uint32_t now = millis();
  checkEnvironment(state);

  // Yield D3/D4/D5 to Nara's sun_lamp when the alarm clock is ringing
  if (state.alarmRinging) {
    wasAlertActive = false;
    ledToggleState = false;
    chaseIndex = 0;
    return;
  }

  // Priority 1: Timer finished -> fast sequential chase (Red -> Green -> Blue) every 150 ms
  if (state.timerFinished) {
    wasAlertActive = true;
    if (now - lastBlinkAt >= FAST_BLINK_MS) {
      lastBlinkAt = now;
      turnOffAllBanks();
      analogWrite(COLOR_PINS[chaseIndex], 255);

      chaseIndex++;
      if (chaseIndex >= 3) {
        chaseIndex = 0;
      }
    }
    return;
  }

  // Priority 2: Extreme heat (>= 35.0 C) and/or high humidity (>= 70.0 %) -> slow blink every 600 ms
  if (tempWarningActive || humWarningActive) {
    wasAlertActive = true;
    if (now - lastBlinkAt >= SLOW_BLINK_MS) {
      lastBlinkAt = now;
      ledToggleState = !ledToggleState;

      turnOffAllBanks();
      if (tempWarningActive && humWarningActive) {
        // Both exceeded: alternate Red (heat) and Blue (humidity)
        analogWrite(ledToggleState ? RED_BANK_PIN : BLUE_BANK_PIN, 255);
      } else if (tempWarningActive) {
        // Extreme heat only: slow blink Red bank (D3)
        if (ledToggleState) {
          analogWrite(RED_BANK_PIN, 255);
        }
      } else {
        // High humidity only: slow blink Blue bank (D5)
        if (ledToggleState) {
          analogWrite(BLUE_BANK_PIN, 255);
        }
      }
    }
    return;
  }

  // Idle: clear LEDs once when alerts end, then yield control to Nara's ambient temperature light
  if (wasAlertActive) {
    turnOffAllBanks();
    wasAlertActive = false;
  }
  ledToggleState = false;
  chaseIndex = 0;
}
