#include "alert_leds.h"

#include <Arduino.h>

#include "../shared/pins.h"

namespace {
enum class AlertPattern : uint8_t {
  NONE,
  ALARM,
  TIMER,
  HIGH_HUMIDITY,
  LOW_HUMIDITY
};

AlertPattern activePattern = AlertPattern::NONE;
uint32_t patternStartedAt = 0;

AlertPattern patternFor(const SystemState& state) {
  if (state.alarmRinging) {
    return AlertPattern::ALARM;
  }
  if (state.timerFinished) {
    return AlertPattern::TIMER;
  }
  if (state.highHumidityAlert) {
    return AlertPattern::HIGH_HUMIDITY;
  }
  if (state.lowHumidityAlert) {
    return AlertPattern::LOW_HUMIDITY;
  }
  return AlertPattern::NONE;
}

void setLeds(bool blueOn, bool greenOn, bool redOn) {
  digitalWrite(BLUE_LED_PIN, blueOn ? HIGH : LOW);
  digitalWrite(GREEN_LED_PIN, greenOn ? HIGH : LOW);
  digitalWrite(RED_LED_PIN, redOn ? HIGH : LOW);
}
}

void initAlertLeds() {
  for (const uint8_t pin : LED_PINS) {
    pinMode(pin, OUTPUT);
    digitalWrite(pin, LOW);
  }
  activePattern = AlertPattern::NONE;
  patternStartedAt = millis();
  setLeds(false, false, false);
}

void updateAlertLeds(const SystemState& state) {
  const AlertPattern nextPattern = patternFor(state);
  if (nextPattern != activePattern) {
    activePattern = nextPattern;
    patternStartedAt = millis();
  }

  if (activePattern != AlertPattern::NONE) {
    const uint32_t elapsed = millis() - patternStartedAt;
    const uint32_t cycleMs =
        activePattern == AlertPattern::ALARM ? 500 :
        (activePattern == AlertPattern::TIMER ? 1000 : 200);
    const bool on = elapsed % cycleMs < cycleMs / 2;
    setLeds(on, on, on);
    return;
  }

  if (!state.dhtReady) {
    setLeds(false, false, false);
  } else if (state.highTempAlert) {
    setLeds(false, false, true);
  } else if (state.lowTempAlert) {
    setLeds(true, false, false);
  } else {
    setLeds(false, true, false);
  }
}
