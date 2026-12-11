#include <Arduino.h>
#include <esp_sleep.h>
#include "pins.h"
#include "dotstar.h"
#include "config.h"
#include "ble_hid.h"
#include "portal.h"

static TinyDotStar sLed;

struct InputState {
    bool     rawLast     = false;
    bool     stable      = false;
    uint32_t lastChange  = 0;
    bool     latched     = false;
    uint32_t pulseUntil  = 0;
};

static InputState sInputs[NUM_INPUTS];

// Setup button state
static bool     sSetupStable      = false;
static bool     sSetupRawLast     = false;
static uint32_t sSetupChangeMs    = 0;
static uint32_t sSetupPressStart  = 0;
static bool     sSetupWaitRelease = false;
static uint8_t  sSetupStage       = 0; // 0=idle, 1=portal-ready (>=1.5s), 2=sleep-ready (>=4.5s)

static uint32_t sProfileFlashUntil = 0;
static float    sBatVolts          = 0.0f;
static int8_t   sBatPct            = -1;
static uint32_t sLastBatReadMs     = 0;

static void updateBattery() {
    uint32_t now = millis();
    if (sLastBatReadMs != 0 && (now - sLastBatReadMs) < 3000) return;
    sLastBatReadMs = now;

    uint32_t mvSum = 0;
    for (uint8_t i = 0; i < 8; i++) {
        mvSum += analogReadMilliVolts(PIN_BAT_VOLT);
    }
    float v = (mvSum / 8.0f) * 1.362f / 1000.0f;
    sBatVolts = v;

    if (v < 2.80f) {
        sBatPct = -1; // No LiPo connected
    } else {
        float pct = (v - 3.30f) / (4.20f - 3.30f) * 100.0f;
        sBatPct = (int8_t)constrain((int)lroundf(pct), 0, 100);
        gBleHid.setBatteryLevel((uint8_t)sBatPct);
    }
    gPortal.setBattery(sBatVolts, sBatPct);
}

static void enterDeepSleep() {
    Serial.println("[Power] Entering deep sleep. Press Setup button to wake.");
    gPortal.stop();
    // Wait until setup button is released so ext0 doesn't immediately re-wake
    while (digitalRead(PIN_SETUP_BTN) == LOW) {
        sLed.setColor(255, 20, 20, 12);
        delay(20);
    }
    sLed.powerOff();
    delay(50);
    esp_sleep_enable_ext0_wakeup((gpio_num_t)PIN_SETUP_BTN, 0);
    esp_deep_sleep_start();
}

static void updateLed(bool anyActive) {
    uint32_t now = millis();
    uint8_t bri = gConfig.ledBrightness;

    // Setup button hold feedback overrides normal LED
    if (sSetupStable && !sSetupWaitRelease) {
        if (sSetupStage == 2) {
            sLed.setColor(255, 30, 30, max<uint8_t>(bri, 12)); // Red = release for Power Off
            return;
        }
        if (sSetupStage == 1) {
            sLed.setColor(255, 255, 255, max<uint8_t>(bri, 12)); // White = release to Toggle Portal
            return;
        }
    }

    const ProfileConfig& prof = gConfig.profiles[gConfig.activeProfile];

    if (now < sProfileFlashUntil) {
        sLed.setHexScaled(prof.ledColor, 100, bri);
        return;
    }

    if (anyActive) {
        sLed.setHexScaled(prof.ledColor, 100, bri);
        return;
    }

    if (gPortal.isRunning() && (now % 2500) < 120) {
        // Periodic white flash to indicate Wi-Fi config mode without hiding profile/mode LED
        sLed.setColor(255, 255, 255, max<uint8_t>(bri, 14));
        return;
    }

    if (sBatPct >= 0 && sBatPct < 20 && (now % 2000) < 220) {
        // Low battery (< 20%): blink red periodically
        sLed.setColor(255, 0, 0, max<uint8_t>(bri, 14));
        return;
    }

    if (gBleHid.isPairingMode()) {
        // Blink Blue in Pairing Mode
        if ((now / 250) % 2 == 0) {
            sLed.setColor(0, 90, 255, max<uint8_t>(bri, 14));
        } else {
            sLed.setColor(0, 0, 0, 0);
        }
        return;
    }

    if (gBleHid.isConnected()) {
        // Steady dim profile color (25% PWM at fixed global current = visually half brightness, no hue shift)
        sLed.setHexScaled(prof.ledColor, 25, bri);
    } else {
        // Auto-connecting to last device: slow pulsing profile color
        float phase = (sinf(now * 0.003f) + 1.0f) * 0.5f;
        uint8_t pct = (uint8_t)(10 + phase * 60);
        sLed.setHexScaled(prof.ledColor, pct, bri);
    }
}

static void handleSetupButton() {
    uint32_t now = millis();
    bool raw = (digitalRead(PIN_SETUP_BTN) == LOW);
    if (raw != sSetupRawLast) {
        sSetupRawLast = raw;
        sSetupChangeMs = now;
    }
    if ((now - sSetupChangeMs) >= gConfig.debounceMs && raw != sSetupStable) {
        sSetupStable = raw;
        if (sSetupStable) {
            if (!sSetupWaitRelease) {
                sSetupPressStart = now;
                sSetupStage = 0;
            }
        } else {
            // Released
            if (sSetupWaitRelease) {
                sSetupWaitRelease = false;
            } else {
                uint32_t held = now - sSetupPressStart;
                if (held >= 4500) {
                    enterDeepSleep();
                } else if (held >= 1500) {
                    if (gPortal.isRunning()) gPortal.stop();
                    else gPortal.start();
                } else if (held >= 20) {
                    // Short press: cycle profile
                    gConfig.activeProfile = (gConfig.activeProfile + 1) % NUM_PROFILES;
                    for (uint8_t i = 0; i < NUM_INPUTS; i++) {
                        sInputs[i].latched = false;
                        sInputs[i].pulseUntil = 0;
                    }
                    configSave();
                    sProfileFlashUntil = now + 450;
                    Serial.printf("[Profile] Switched to %u (%s)\n",
                                  gConfig.activeProfile + 1,
                                  gConfig.profiles[gConfig.activeProfile].name);
                }
            }
            sSetupStage = 0;
        }
    }

    if (sSetupStable && !sSetupWaitRelease) {
        uint32_t held = now - sSetupPressStart;
        if (held >= 4500)      sSetupStage = 2;
        else if (held >= 1500) sSetupStage = 1;
        else                   sSetupStage = 0;
    }
}

static void playRainbow(uint32_t durationMs) {
    uint32_t start = millis();
    uint8_t bri = max<uint8_t>(gConfig.ledBrightness, 12);
    while (millis() - start < durationMs) {
        uint16_t hue = ((millis() - start) * 720UL) / durationMs;
        sLed.setHue(hue % 360, bri);
        delay(16);
    }
}

void setup() {
    Serial.begin(115200);
    delay(50);

    pinMode(PIN_SETUP_BTN, INPUT_PULLUP);
    pinMode(PIN_BAT_VOLT, INPUT);
    pinMode(PIN_BAT_CHARGE, INPUT);
    for (uint8_t i = 0; i < NUM_INPUTS; i++) {
        pinMode(INPUT_PINS[i], INPUT_PULLUP);
    }

    sLed.begin();
    bool enterPairingMode = false;

    // Require long press (>= 1.5s) to wake from deep sleep; 9s+ enters Pairing Mode
    if (esp_sleep_get_wakeup_cause() == ESP_SLEEP_WAKEUP_EXT0) {
        uint32_t wakeStart = millis();
        uint32_t held = 0;
        while (digitalRead(PIN_SETUP_BTN) == LOW) {
            held = millis() - wakeStart;
            if (held >= 9000) {
                if ((millis() / 200) % 2 == 0) sLed.setColor(0, 90, 255, 16);
                else sLed.setColor(0, 0, 0, 0);
            } else if (held >= 1500) {
                sLed.setColor(0, 220, 120, 10);
            }
            delay(15);
        }
        if (held < 1500) {
            sLed.powerOff();
            delay(20);
            esp_sleep_enable_ext0_wakeup((gpio_num_t)PIN_SETUP_BTN, 0);
            esp_deep_sleep_start();
        }
        if (held >= 9000) {
            enterPairingMode = true;
        }
        sSetupWaitRelease = false;
    } else if (digitalRead(PIN_SETUP_BTN) == LOW) {
        sSetupWaitRelease = true;
    }

    Serial.println("\n=== PicoSwitch Booting ===");
    configInitAndLoad();
    playRainbow(2000);

    gBleHid.begin(gConfig.deviceName, enterPairingMode);

    if (gConfig.portalOnBoot) {
        gPortal.start();
    }

    Serial.printf("[Ready] BLE Name: %s | Profile: %s | Pairing: %s\n",
                  gConfig.deviceName,
                  gConfig.profiles[gConfig.activeProfile].name,
                  gBleHid.isPairingMode() ? "YES" : "Auto-Connect");
}

void loop() {
    uint32_t now = millis();

    handleSetupButton();
    gPortal.handleClient();
    updateBattery();

    const ProfileConfig& prof = gConfig.profiles[gConfig.activeProfile];
    gBleHid.resetFrame();

    uint8_t liveMask = 0;
    bool anyActive = false;

    for (uint8_t i = 0; i < NUM_INPUTS; i++) {
        bool raw = (digitalRead(INPUT_PINS[i]) == LOW);
        if (raw != sInputs[i].rawLast) {
            sInputs[i].rawLast = raw;
            sInputs[i].lastChange = now;
        }

        bool risingEdge = false;
        if ((now - sInputs[i].lastChange) >= gConfig.debounceMs && raw != sInputs[i].stable) {
            sInputs[i].stable = raw;
            if (raw) risingEdge = true;
        }

        if (sInputs[i].stable) {
            liveMask |= (1 << i);
        }

        const InputMapping& m = prof.inputs[i];
        bool active = false;

        switch (m.behavior) {
            case BEH_MOMENTARY:
                active = sInputs[i].stable;
                break;
            case BEH_TOGGLE:
                if (risingEdge) sInputs[i].latched = !sInputs[i].latched;
                active = sInputs[i].latched;
                break;
            case BEH_PULSE:
                if (risingEdge) sInputs[i].pulseUntil = now + gConfig.pulseMs;
                active = (now < sInputs[i].pulseUntil);
                break;
            case BEH_TURBO:
                if (sInputs[i].stable) {
                    uint32_t period = 1000 / max<uint8_t>(1, gConfig.turboHz);
                    active = ((now % period) < (period / 2));
                }
                break;
            case BEH_MACRO:
                if (risingEdge && m.macroCount > 0) {
                    anyActive = true;
                    updateLed(true);
                    for (uint8_t s = 0; s < m.macroCount && s < MAX_MACRO_STEPS; s++) {
                        gBleHid.sendMacroStep(m.macro[s], gConfig.serialBridge);
                    }
                }
                break;
        }

        if (active) {
            anyActive = true;
            gBleHid.applyAction(m.actionType, m.code, m.mod, gConfig.mouseSpeed);
        }
    }

    gBleHid.flushFrame(gConfig.serialBridge);
    gPortal.setLiveInputMask(liveMask);
    gPortal.setBleConnected(gBleHid.isConnected());
    updateLed(anyActive);

    delay(2);
}
