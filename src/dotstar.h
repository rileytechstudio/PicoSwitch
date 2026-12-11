#pragma once

#include <Arduino.h>
#include "pins.h"

class TinyDotStar {
public:
    void begin() {
        pinMode(PIN_DOTSTAR_PWR, OUTPUT);
        digitalWrite(PIN_DOTSTAR_PWR, HIGH);
        pinMode(PIN_DOTSTAR_DATA, OUTPUT);
        pinMode(PIN_DOTSTAR_CLK, OUTPUT);
        digitalWrite(PIN_DOTSTAR_DATA, LOW);
        digitalWrite(PIN_DOTSTAR_CLK, LOW);
        delay(2);
        setColor(0, 0, 0, 0);
    }

    void powerOff() {
        setColor(0, 0, 0, 0);
        digitalWrite(PIN_DOTSTAR_PWR, LOW);
    }

    // brightness: 0..31
    void setColor(uint8_t r, uint8_t g, uint8_t b, uint8_t brightness = 10) {
        if (brightness > 31) brightness = 31;
        // Start frame (32 bits of 0)
        writeByte(0x00);
        writeByte(0x00);
        writeByte(0x00);
        writeByte(0x00);

        // LED frame: 0b111xxxxx brightness, B, G, R
        writeByte(0xE0 | brightness);
        writeByte(b);
        writeByte(g);
        writeByte(r);

        // End frame (32 bits of 1)
        writeByte(0xFF);
        writeByte(0xFF);
        writeByte(0xFF);
        writeByte(0xFF);
    }

    void setHex(uint32_t rgb, uint8_t brightness = 10) {
        setColor((rgb >> 16) & 0xFF, (rgb >> 8) & 0xFF, rgb & 0xFF, brightness);
    }

    // Scale RGB channels (0..100%) at a fixed APA102 global current so hue doesn't shift
    void setHexScaled(uint32_t rgb, uint8_t pct, uint8_t brightness = 16) {
        uint8_t r = (((rgb >> 16) & 0xFF) * pct) / 100;
        uint8_t g = (((rgb >> 8) & 0xFF) * pct) / 100;
        uint8_t b = ((rgb & 0xFF) * pct) / 100;
        setColor(r, g, b, brightness);
    }

    // hue: 0..359
    void setHue(uint16_t hue, uint8_t brightness = 12) {
        uint8_t region = (hue % 360) / 60;
        uint8_t rem = ((hue % 60) * 255) / 60;
        uint8_t r = 0, g = 0, b = 0;
        switch (region) {
            case 0: r = 255; g = rem; b = 0; break;
            case 1: r = 255 - rem; g = 255; b = 0; break;
            case 2: r = 0; g = 255; b = rem; break;
            case 3: r = 0; g = 255 - rem; b = 255; break;
            case 4: r = rem; g = 0; b = 255; break;
            default: r = 255; g = 0; b = 255 - rem; break;
        }
        setColor(r, g, b, brightness);
    }

private:
    void writeByte(uint8_t val) {
        for (int i = 7; i >= 0; i--) {
            digitalWrite(PIN_DOTSTAR_DATA, (val >> i) & 0x01);
            digitalWrite(PIN_DOTSTAR_CLK, HIGH);
            digitalWrite(PIN_DOTSTAR_CLK, LOW);
        }
    }
};
