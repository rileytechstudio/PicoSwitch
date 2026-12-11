#pragma once

#include <Arduino.h>
#include "config.h"

class CompositeBleHid {
public:
    void begin(const char* deviceName, bool enterPairingMode = false);
    bool isConnected() const;
    bool isPairingMode() const;
    void clearBonds();
    void setBatteryLevel(uint8_t pct);

    // State accumulation for the current frame (from active Momentary/Toggle/Pulse/Turbo inputs)
    void resetFrame();
    void applyAction(uint8_t actionType, uint16_t code, uint8_t mod, int8_t mouseSpeed);
    void flushFrame(bool serialBridge);

    // Direct one-shot helpers (used by Macro runner)
    void sendMacroStep(const MacroStep& step, bool serialBridge);

private:
    void sendGamepadReport(uint16_t buttons, uint8_t hat, int8_t lx, int8_t ly, int8_t rx, int8_t ry);
    void sendKeyboardReport(uint8_t mod, const uint8_t keys[6]);
    void sendConsumerReport(uint16_t usage);
    void sendMouseReport(uint8_t buttons, int8_t dx, int8_t dy, int8_t wheel);

    // Current frame accumulators
    uint16_t _gpButtons = 0;
    uint8_t  _gpDpadMask = 0; // bit0=Up, bit1=Right, bit2=Down, bit3=Left
    int8_t   _gpLX = 0, _gpLY = 0, _gpRX = 0, _gpRY = 0;

    uint8_t  _kbMod = 0;
    uint8_t  _kbKeys[6] = {0};
    uint8_t  _kbKeyCount = 0;

    uint16_t _consumerUsage = 0;

    uint8_t  _mouseBtns = 0;
    int8_t   _mouseDX = 0, _mouseDY = 0, _mouseWheel = 0;

    // Previous sent states (to avoid flooding BLE notifications when idle)
    uint16_t _prevGpButtons = 0;
    uint8_t  _prevGpHat = 0;
    int8_t   _prevGpLX = 0, _prevGpLY = 0, _prevGpRX = 0, _prevGpRY = 0;

    uint8_t  _prevKbMod = 0;
    uint8_t  _prevKbKeys[6] = {0};

    uint16_t _prevConsumer = 0;

    uint8_t  _prevMouseBtns = 0;
    uint32_t _lastMouseMoveMs = 0;
};

extern CompositeBleHid gBleHid;
