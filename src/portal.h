#pragma once

#include <Arduino.h>

class CaptivePortal {
public:
    void start();
    void stop();
    void handleClient();
    bool isRunning() const { return _running; }

    // Updated by main loop so the web UI can show live switch presses
    void setLiveInputMask(uint8_t mask) { _liveMask = mask; }
    void setBleConnected(bool conn) { _bleConnected = conn; }

private:
    bool    _running      = false;
    uint8_t _liveMask     = 0;
    bool    _bleConnected = false;
};

extern CaptivePortal gPortal;
