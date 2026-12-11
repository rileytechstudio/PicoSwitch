#include "config.h"
#include <LittleFS.h>
#include <ArduinoJson.h>

DeviceConfig gConfig;
static const char* CONFIG_PATH = "/config.json";

void configLoadDefaults() {
    strlcpy(gConfig.deviceName, "PicoSwitch", sizeof(gConfig.deviceName));
    gConfig.activeProfile = 0;
    gConfig.debounceMs    = 15;
    gConfig.pulseMs       = 80;
    gConfig.turboHz       = 10;
    gConfig.mouseSpeed    = 8;
    gConfig.ledBrightness = 16;
    gConfig.serialBridge  = false;
    gConfig.portalOnBoot  = false;

    for (uint8_t p = 0; p < NUM_PROFILES; p++) {
        for (uint8_t i = 0; i < NUM_INPUTS; i++) {
            gConfig.profiles[p].inputs[i] = InputMapping{};
        }
    }

    // Profile 0: Yellow (60°, XAC-style Gamepad)
    strlcpy(gConfig.profiles[0].name, "Yellow", 24);
    gConfig.profiles[0].ledColor = 0xFFFF00;
    gConfig.profiles[0].inputs[0] = { ACT_GAMEPAD_BTN,  0, 0, BEH_MOMENTARY, 0, {} }; // Pad 1: A
    gConfig.profiles[0].inputs[1] = { ACT_GAMEPAD_BTN,  1, 0, BEH_MOMENTARY, 0, {} }; // Pad 2: B
    gConfig.profiles[0].inputs[2] = { ACT_GAMEPAD_DPAD, 4, 0, BEH_MOMENTARY, 0, {} }; // Jack 1: D-Left
    gConfig.profiles[0].inputs[3] = { ACT_GAMEPAD_DPAD, 2, 0, BEH_MOMENTARY, 0, {} }; // Jack 2: D-Right
    gConfig.profiles[0].inputs[4] = { ACT_GAMEPAD_DPAD, 1, 0, BEH_MOMENTARY, 0, {} }; // Jack 3: D-Up
    gConfig.profiles[0].inputs[5] = { ACT_GAMEPAD_DPAD, 3, 0, BEH_MOMENTARY, 0, {} }; // Jack 4: D-Down

    // Profile 1: Green (120°, Joy-to-Key)
    strlcpy(gConfig.profiles[1].name, "Green", 24);
    gConfig.profiles[1].ledColor = 0x00FF00;
    gConfig.profiles[1].inputs[0] = { ACT_KEY, 0x2C, 0, BEH_MOMENTARY, 0, {} }; // Pad 1: Space
    gConfig.profiles[1].inputs[1] = { ACT_KEY, 0x28, 0, BEH_MOMENTARY, 0, {} }; // Pad 2: Enter
    gConfig.profiles[1].inputs[2] = { ACT_KEY, 0x50, 0, BEH_MOMENTARY, 0, {} }; // Jack 1: Left
    gConfig.profiles[1].inputs[3] = { ACT_KEY, 0x4F, 0, BEH_MOMENTARY, 0, {} }; // Jack 2: Right
    gConfig.profiles[1].inputs[4] = { ACT_KEY, 0x52, 0, BEH_MOMENTARY, 0, {} }; // Jack 3: Up
    gConfig.profiles[1].inputs[5] = { ACT_KEY, 0x51, 0, BEH_MOMENTARY, 0, {} }; // Jack 4: Down

    // Profile 2: Cyan (Aqua/Ice-Cyan tuned for APA102 so it's distinct from Green)
    strlcpy(gConfig.profiles[2].name, "Cyan", 24);
    gConfig.profiles[2].ledColor = 0x0078FF;
    gConfig.profiles[2].inputs[0] = { ACT_MOUSE_BTN,  1, 0, BEH_MOMENTARY, 0, {} }; // Pad 1: Left Click
    gConfig.profiles[2].inputs[1] = { ACT_MOUSE_BTN,  2, 0, BEH_MOMENTARY, 0, {} }; // Pad 2: Right Click
    gConfig.profiles[2].inputs[2] = { ACT_MOUSE_MOVE, 4, 0, BEH_MOMENTARY, 0, {} }; // Jack 1: Mouse Left
    gConfig.profiles[2].inputs[3] = { ACT_MOUSE_MOVE, 2, 0, BEH_MOMENTARY, 0, {} }; // Jack 2: Mouse Right
    gConfig.profiles[2].inputs[4] = { ACT_MOUSE_MOVE, 1, 0, BEH_MOMENTARY, 0, {} }; // Jack 3: Mouse Up
    gConfig.profiles[2].inputs[5] = { ACT_MOUSE_MOVE, 3, 0, BEH_MOMENTARY, 0, {} }; // Jack 4: Mouse Down

    // Profile 3: Magenta (color-calibrated toward Blue for Red-heavy APA102)
    strlcpy(gConfig.profiles[3].name, "Magenta", 24);
    gConfig.profiles[3].ledColor = 0x4800FF;
    gConfig.profiles[3].inputs[0] = { ACT_CONSUMER, 1, 0, BEH_PULSE,     0, {} }; // Pad 1: Play/Pause
    gConfig.profiles[3].inputs[1] = { ACT_CONSUMER, 2, 0, BEH_PULSE,     0, {} }; // Pad 2: Next
    gConfig.profiles[3].inputs[2] = { ACT_CONSUMER, 5, 0, BEH_MOMENTARY, 0, {} }; // Jack 1: Vol Down
    gConfig.profiles[3].inputs[3] = { ACT_CONSUMER, 4, 0, BEH_MOMENTARY, 0, {} }; // Jack 2: Vol Up
    gConfig.profiles[3].inputs[4] = { ACT_KEY,   0x2B, 0, BEH_MOMENTARY, 0, {} }; // Jack 3: Tab
    gConfig.profiles[3].inputs[5] = { ACT_KEY,   0x2C, 0, BEH_MOMENTARY, 0, {} }; // Jack 4: Space
}

String configToJsonString() {
    JsonDocument doc;
    doc["deviceName"]    = gConfig.deviceName;
    doc["activeProfile"] = gConfig.activeProfile;
    doc["debounceMs"]    = gConfig.debounceMs;
    doc["pulseMs"]       = gConfig.pulseMs;
    doc["turboHz"]       = gConfig.turboHz;
    doc["mouseSpeed"]    = gConfig.mouseSpeed;
    doc["ledBrightness"] = gConfig.ledBrightness;
    doc["serialBridge"]  = gConfig.serialBridge;
    doc["portalOnBoot"]  = gConfig.portalOnBoot;

    JsonArray profiles = doc["profiles"].to<JsonArray>();
    for (uint8_t p = 0; p < NUM_PROFILES; p++) {
        JsonObject po = profiles.add<JsonObject>();
        po["name"] = gConfig.profiles[p].name;
        po["ledColor"] = gConfig.profiles[p].ledColor;
        JsonArray inputs = po["inputs"].to<JsonArray>();
        for (uint8_t i = 0; i < NUM_INPUTS; i++) {
            const InputMapping& m = gConfig.profiles[p].inputs[i];
            JsonObject io = inputs.add<JsonObject>();
            io["actionType"] = m.actionType;
            io["code"]       = m.code;
            io["mod"]        = m.mod;
            io["behavior"]   = m.behavior;
            if (m.macroCount > 0) {
                JsonArray ma = io["macro"].to<JsonArray>();
                for (uint8_t s = 0; s < m.macroCount && s < MAX_MACRO_STEPS; s++) {
                    JsonObject so = ma.add<JsonObject>();
                    so["kind"]    = m.macro[s].kind;
                    so["code"]    = m.macro[s].code;
                    so["mod"]     = m.macro[s].mod;
                    so["delayMs"] = m.macro[s].delayMs;
                }
            }
        }
    }

    String out;
    doc["cfgVer"] = 7;
    serializeJson(doc, out);
    return out;
}

bool configFromJsonString(const String& json) {
    JsonDocument doc;
    DeserializationError err = deserializeJson(doc, json);
    if (err) return false;
    if ((doc["cfgVer"] | 1) < 2) return false;

    if (doc["deviceName"].is<const char*>()) {
        strlcpy(gConfig.deviceName, doc["deviceName"].as<const char*>(), sizeof(gConfig.deviceName));
        if (strlen(gConfig.deviceName) == 0 || ((doc["cfgVer"] | 1) < 3 && strcmp(gConfig.deviceName, "TinyXAC") == 0)) {
            strlcpy(gConfig.deviceName, "PicoSwitch", sizeof(gConfig.deviceName));
        }
    }
    if (doc["activeProfile"].is<uint8_t>()) {
        uint8_t ap = doc["activeProfile"].as<uint8_t>();
        if (ap < NUM_PROFILES) gConfig.activeProfile = ap;
    }
    if (doc["debounceMs"].is<uint16_t>())    gConfig.debounceMs    = constrain(doc["debounceMs"].as<int>(), 2, 200);
    if (doc["pulseMs"].is<uint16_t>())       gConfig.pulseMs       = constrain(doc["pulseMs"].as<int>(), 20, 1000);
    if (doc["turboHz"].is<uint8_t>())        gConfig.turboHz       = constrain(doc["turboHz"].as<int>(), 1, 30);
    if (doc["mouseSpeed"].is<uint8_t>())     gConfig.mouseSpeed    = constrain(doc["mouseSpeed"].as<int>(), 1, 30);
    if (doc["ledBrightness"].is<uint8_t>())  gConfig.ledBrightness = constrain(doc["ledBrightness"].as<int>(), 0, 31);
    if (doc["serialBridge"].is<bool>())      gConfig.serialBridge  = doc["serialBridge"].as<bool>();
    if (doc["portalOnBoot"].is<bool>())      gConfig.portalOnBoot  = doc["portalOnBoot"].as<bool>();

    if (doc["profiles"].is<JsonArray>()) {
        JsonArray profiles = doc["profiles"].as<JsonArray>();
        uint8_t ver = doc["cfgVer"] | 1;
        uint8_t p = 0;
        for (JsonObject po : profiles) {
            if (p >= NUM_PROFILES) break;
            if (ver >= 7) {
                if (po["name"].is<const char*>()) {
                    strlcpy(gConfig.profiles[p].name, po["name"].as<const char*>(), sizeof(gConfig.profiles[p].name));
                }
                if (po["ledColor"].is<uint32_t>()) {
                    gConfig.profiles[p].ledColor = po["ledColor"].as<uint32_t>();
                }
            }
            if (po["inputs"].is<JsonArray>()) {
                JsonArray inputs = po["inputs"].as<JsonArray>();
                uint8_t i = 0;
                for (JsonObject io : inputs) {
                    if (i >= NUM_INPUTS) break;
                    InputMapping& m = gConfig.profiles[p].inputs[i];
                    m.actionType = io["actionType"] | ACT_NONE;
                    m.code       = io["code"] | 0;
                    m.mod        = io["mod"] | 0;
                    m.behavior   = io["behavior"] | BEH_MOMENTARY;
                    m.macroCount = 0;
                    if (io["macro"].is<JsonArray>()) {
                        JsonArray ma = io["macro"].as<JsonArray>();
                        for (JsonObject so : ma) {
                            if (m.macroCount >= MAX_MACRO_STEPS) break;
                            MacroStep& st = m.macro[m.macroCount++];
                            st.kind    = so["kind"] | MSTEP_KEY_TAP;
                            st.code    = so["code"] | 0;
                            st.mod     = so["mod"] | 0;
                            st.delayMs = so["delayMs"] | 50;
                        }
                    }
                    i++;
                }
            }
            p++;
        }
    }
    return true;
}

bool configInitAndLoad() {
    configLoadDefaults();
    if (!LittleFS.begin(true)) {
        return false;
    }
    if (!LittleFS.exists(CONFIG_PATH)) {
        configSave();
        return true;
    }
    File f = LittleFS.open(CONFIG_PATH, "r");
    if (!f) return false;
    String json = f.readString();
    f.close();
    if (!configFromJsonString(json)) {
        configLoadDefaults();
        configSave();
        return false;
    }
    return true;
}

bool configSave() {
    File f = LittleFS.open(CONFIG_PATH, "w");
    if (!f) return false;
    String json = configToJsonString();
    size_t written = f.print(json);
    f.close();
    return written == json.length();
}
