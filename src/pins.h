#pragma once

#include <Arduino.h>

// Unexpected Maker TinyPICO (ESP32-PICO-D4) Pinout
// All switches are wired active-LOW to GND using internal pull-ups.

constexpr uint8_t PIN_SETUP_BTN = 33; // Setup / Power button (RTC_GPIO8, supports ext0 deep sleep wake)

constexpr uint8_t PIN_PAD_1     = 32; // Built-in Paddle 1
constexpr uint8_t PIN_PAD_2     = 26; // Built-in Paddle 2

constexpr uint8_t PIN_JACK_1    = 4;  // 3.5mm Jack 1
constexpr uint8_t PIN_JACK_2    = 14; // 3.5mm Jack 2
constexpr uint8_t PIN_JACK_3    = 15; // 3.5mm Jack 3
constexpr uint8_t PIN_JACK_4    = 27; // 3.5mm Jack 4

constexpr uint8_t NUM_INPUTS    = 6;

constexpr uint8_t INPUT_PINS[NUM_INPUTS] = {
    PIN_PAD_1,
    PIN_PAD_2,
    PIN_JACK_1,
    PIN_JACK_2,
    PIN_JACK_3,
    PIN_JACK_4
};

inline const char* INPUT_NAMES[NUM_INPUTS] = {
    "Paddle 1",
    "Paddle 2",
    "Jack 1",
    "Jack 2",
    "Jack 3",
    "Jack 4"
};

// TinyPICO Built-in APA102 (DotStar) RGB LED
constexpr uint8_t PIN_DOTSTAR_DATA = 2;
constexpr uint8_t PIN_DOTSTAR_CLK  = 12;
constexpr uint8_t PIN_DOTSTAR_PWR  = 13;

// TinyPICO Battery Monitoring (input-only pins)
constexpr uint8_t PIN_BAT_VOLT     = 35; // 160k / 442k divider
constexpr uint8_t PIN_BAT_CHARGE   = 34; // MCP73831 STAT
