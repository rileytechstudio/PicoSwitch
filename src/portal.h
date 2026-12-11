#pragma once

#include <Arduino.h>

class CaptivePortal {
public:
    void start();
    void stop();
    void handleClient();
    bool isRunning() const { return _running; }

    // Updated by main loop so the web UI can show live switch presses & battery
    void setLiveInputMask(uint8_t mask) { _liveMask = mask; }
    void setBleConnected(bool conn) { _bleConnected = conn; }
    void setBattery(float volts, int8_t pct) { _batVolts = volts; _batPct = pct; }

private:
    bool     _running       = false;
    uint8_t  _liveMask      = 0;
    bool     _bleConnected  = false;
    float    _batVolts      = 0.0f;
    int8_t   _batPct        = -1;
    uint32_t _lastClientMs  = 0;
};

extern CaptivePortal gPortal;
