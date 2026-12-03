# Talkie Toaster — Master Firmware Scope

The executable firmware contains the root `TalkieToaster.ino`, its PlatformIO
bridge in `src/main.cpp`, the core module, TFT, alert LED, and audio modules,
and shared definitions. The sun-lamp module in `02_nara_sun_lamp/` remains
separate and is excluded from the master build until it is integrated.

## Hardware constraints

- The Arduino Due uses 3.3 V logic and is not 5 V tolerant.
- Use `SerialUSB` for logging, but never block setup waiting for a serial
  connection.
- Phase 1 power is through the Due Micro-USB port. Do not use a 5 V power
  bank on the barrel jack.
- Do not power the DC motor, SG90 servo, or DFPlayer from the Due's 3V3/5V
  pins. Use separate, appropriately rated supplies and connect their grounds
  to Due GND.
- For Phase 2, verify the external buck converter output before attaching
  loads, and use a common ground.
- Preserve the canonical pin assignments in `shared/pins.h`.

## Master core behavior

- Read DS3231 and DHT11 sensors using non-blocking intervals. Continue if
  either device is unavailable.
- Evaluate an enabled alarm against RTC time, a countdown timer, and high/low
  temperature thresholds.
- Use interrupt-driven encoder input and debounced button handling.
- The mode/reset button cycles through Home, alarm setup, and timer setup;
  holding it in Home opens the on-screen controls guide. A short press of
  either button exits the guide to Home. In alarm setup,
  rotation edits the selected hour or minute, short press changes the selected
  field, and long encoder press toggles the alarm. Holding the mode/reset
  button resets the alarm to 00:00 and disables it. In timer setup, rotation changes
  the selected hour, minute, or second in one-unit or 10-second steps,
  respectively, up to 24 hours. Short press advances the field; long press
  starts or pauses the timer; holding the mode/reset button resets it to 00:00:00.
- Long press toggles the motor request in normal mode; the motor also starts
  automatically at high temperature or humidity. While an alarm is active,
  short press dismisses it and long press snoozes it for five minutes.
- Drive the motor through its transistor driver on D10 and sweep the SG90
  signal on D9 between 0 and 180 degrees while the motor is running.
- Use `millis()` for timing. Do not use `delay()` in the main loop or update
  functions.

## Files

```text
TalkieToaster.ino
src/main.cpp
01_angie_feng_master_core/
  core_logic.h
  core_logic.cpp
  test_core.ino
shared/
  pins.h
  system_state.h
02_nara_sun_lamp/
  sun_lamp.h
  sun_lamp.cpp
03_faith_tft_ui/
  tft_ui.h
  tft_ui.cpp
04_thang_alert_leds/
  alert_leds.h
  alert_leds.cpp
05_binhao_audio/
  audio_player.h
  audio_player.cpp
```
