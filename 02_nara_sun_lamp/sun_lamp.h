#pragma once

#include <Arduino.h>
#include "../shared/pins.h"

namespace sunlamp {

// Breadboard LED bank pins on Arduino Due (shared with 04_thang_alert_leds)
constexpr uint8_t RED_PIN = 3;    // 3x Red LEDs (hot)
constexpr uint8_t GREEN_PIN = 4;  // 3x Green LEDs (room temperature)
constexpr uint8_t BLUE_PIN = 5;   // 3x Blue LEDs (cold)

// Temperature thresholds in Celsius (adjust to taste)
constexpr float COLD_MAX_C = 18.0f;  // below 18.0 C -> Blue
constexpr float HOT_MIN_C = 25.0f;   // 25.0 C and above -> Red
                                     // 18.0 C up to 25.0 C -> Green

constexpr uint8_t MAX_BRIGHTNESS = 255;  // 0-255 brightness of the lit colour

// Module lifecycle functions
void begin();

// tempC:           latest temperature in C (NAN if there is no valid reading)
// alertLedsActive: true while 04_thang_alert_leds is showing an alert on
//                  D3-D5 (alarm, timer or warning). The sun lamp then leaves
//                  the pins alone, and shows the temperature colour again as
//                  soon as the alert ends.
void update(float tempC, bool alertLedsActive);

}  // namespace sunlamp
