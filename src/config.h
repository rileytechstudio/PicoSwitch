#pragma once

#include <Arduino.h>
#include "pins.h"

constexpr uint8_t NUM_PROFILES    = 4;
constexpr uint8_t MAX_MACRO_STEPS = 8;

enum ActionType : uint8_t {
    ACT_NONE          = 0,
    ACT_GAMEPAD_BTN   = 1,  // code = 0..15 (A,B,X,Y,LB,RB,LT,RT,Back,Start,L3,R3,Home,etc.)
    ACT_GAMEPAD_DPAD  = 2,  // code = 1:Up, 2:Right, 3:Down, 4:Left
    ACT_GAMEPAD_LSTICK= 3,  // code = 1:Up, 2:Right, 3:Down, 4:Left
    ACT_GAMEPAD_RSTICK= 4,  // code = 1:Up, 2:Right, 3:Down, 4:Left
    ACT_KEY           = 5,  // code = HID usage ID (0x04..0x65), mod = modifier bitmask
    ACT_MOUSE_BTN     = 6,  // code = bitmask (1:Left, 2:Right, 4:Middle, 8:Back, 16:Forward)
    ACT_MOUSE_MOVE    = 7,  // code = 1:Up, 2:Right, 3:Down, 4:Left, 5:UpLeft, 6:UpRight, 7:DnLeft, 8:DnRight
    ACT_MOUSE_SCROLL  = 8,  // code = 1:ScrollUp, 2:ScrollDown
    ACT_CONSUMER      = 9   // code = 1:PlayPause, 2:Next, 3:Prev, 4:VolUp, 5:VolDown, 6:Mute, 7:Home, 8:Back
};

enum InputBehavior : uint8_t {
    BEH_MOMENTARY = 0,
    BEH_TOGGLE    = 1,
    BEH_PULSE     = 2,
    BEH_TURBO     = 3,
    BEH_MACRO     = 4
};

enum MacroStepKind : uint8_t {
    MSTEP_KEY_TAP     = 0, // tap HID key + mod
    MSTEP_GAMEPAD_TAP = 1, // tap gamepad button
    MSTEP_MOUSE_TAP   = 2, // click mouse button
    MSTEP_DELAY       = 3  // wait (value = ms)
};

struct MacroStep {
    uint8_t  kind  = MSTEP_KEY_TAP;
    uint16_t code  = 0;
    uint8_t  mod   = 0;
    uint16_t delayMs = 50;
};

struct InputMapping {
    uint8_t   actionType = ACT_NONE;
    uint16_t  code       = 0;
    uint8_t   mod        = 0;
    uint8_t   behavior   = BEH_MOMENTARY;
    uint8_t   macroCount = 0;
    MacroStep macro[MAX_MACRO_STEPS];
};

struct ProfileConfig {
    char         name[24] = "Profile";
    uint32_t     ledColor = 0x00FF66;
    InputMapping inputs[NUM_INPUTS];
};

struct DeviceConfig {
    char          deviceName[24] = "PicoSwitch";
    uint8_t       activeProfile  = 0;
    uint16_t      debounceMs     = 15;
    uint16_t      pulseMs        = 80;
    uint8_t       turboHz        = 10;
    uint8_t       mouseSpeed     = 8;
    uint8_t       ledBrightness  = 16;
    bool          serialBridge   = false;
    bool          portalOnBoot   = false;
    ProfileConfig profiles[NUM_PROFILES];
};

extern DeviceConfig gConfig;

void configLoadDefaults();
bool configInitAndLoad();
bool configSave();
String configToJsonString();
bool configFromJsonString(const String& json);
