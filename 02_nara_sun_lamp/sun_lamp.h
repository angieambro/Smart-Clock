#pragma once

#include <Arduino.h>
#include "pins.h"

namespace sunlamp {

// Breadboard LED bank pins on Arduino Due
constexpr uint8_t RED_PIN = 3;    // 3x Red LEDs (hot)
constexpr uint8_t GREEN_PIN = 4;  // 3x Green LEDs (warm / room temp)
constexpr uint8_t BLUE_PIN = 5;   // 3x Blue LEDs (cold)

// Temperature thresholds in Celsius (adjust to taste)
constexpr float COLD_MAX_C = 18.0f;  // Below 18.0°C -> Blue
constexpr float HOT_MIN_C = 26.0f;   // 26.0°C and above -> Red
                                     // 18.0°C to 26.0°C -> Green

// Brightness and alarm wave timing
constexpr uint8_t MAX_BRIGHTNESS = 255;  // 0-255 overall brightness cap
constexpr uint32_t ALARM_WAVE_MS = 900;  // Full Red -> Green -> Blue wave cycle (ms)

// Module lifecycle functions
void begin();
void update(float tempC, bool alarmActive);

}  // namespace sunlamp
  updateSunlamp();
}
