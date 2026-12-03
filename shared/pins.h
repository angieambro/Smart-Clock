#pragma once

#include <Arduino.h>

// Final update: all project code is complete.
constexpr uint8_t BLUE_LED_PIN = 5;
constexpr uint8_t GREEN_LED_PIN = 4;
constexpr uint8_t RED_LED_PIN = 3;
constexpr uint8_t LED_PINS[] = {
    BLUE_LED_PIN, GREEN_LED_PIN, RED_LED_PIN};
constexpr uint8_t DHT_PIN = 7;
constexpr uint8_t SERVO_PIN = 9;
constexpr uint8_t MOTOR_PIN = 10;

constexpr uint8_t TFT_RESET_PIN = 22;
constexpr uint8_t TFT_DC_PIN = 24;
constexpr uint8_t TFT_CS_PIN = 26;
constexpr uint8_t TFT_BACKLIGHT_PIN = 28;
constexpr uint8_t ENCODER_A_PIN = 30;
constexpr uint8_t ENCODER_B_PIN = 32;
constexpr uint8_t ENCODER_PUSH_PIN = 34;
constexpr uint8_t MODE_BUTTON_PIN = 36;

// RTC uses the Due's SDA1/SCL1 pins through Wire1.
