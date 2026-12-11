#include "ble_hid.h"
#include <NimBLEDevice.h>
#include <NimBLEHIDDevice.h>

CompositeBleHid gBleHid;

static NimBLEServer*         sServer       = nullptr;
static NimBLEHIDDevice*      sHid          = nullptr;
static NimBLECharacteristic* sInputGamepad = nullptr;
static NimBLECharacteristic* sInputKeybd   = nullptr;
static NimBLECharacteristic* sInputConsum  = nullptr;
static NimBLECharacteristic* sInputMouse   = nullptr;
static bool                  sConnected    = false;
static bool                  sPairingMode  = false;

static const uint8_t REPORT_MAP_DESKTOP[] = {
    // ========================= Report ID 1: Mouse =========================
    0x05, 0x01,        // Usage Page (Generic Desktop)
    0x09, 0x02,        // Usage (Mouse)
    0xA1, 0x01,        // Collection (Application)
    0x85, 0x01,        //   Report ID (1)
    0x09, 0x01,        //   Usage (Pointer)
    0xA1, 0x00,        //   Collection (Physical)
    0x05, 0x09,        //     Usage Page (Button)
    0x19, 0x01,        //     Usage Minimum (Button 1)
    0x29, 0x05,        //     Usage Maximum (Button 5)
    0x15, 0x00,        //     Logical Minimum (0)
    0x25, 0x01,        //     Logical Maximum (1)
    0x95, 0x05,        //     Report Count (5)
    0x75, 0x01,        //     Report Size (1)
    0x81, 0x02,        //     Input (Data, Var, Abs)
    0x95, 0x01,        //     Report Count (1)
    0x75, 0x03,        //     Report Size (3)
    0x81, 0x01,        //     Input (Const)
    0x05, 0x01,        //     Usage Page (Generic Desktop)
    0x09, 0x30,        //     Usage (X)
    0x09, 0x31,        //     Usage (Y)
    0x09, 0x38,        //     Usage (Wheel)
    0x15, 0x81,        //     Logical Minimum (-127)
    0x25, 0x7F,        //     Logical Maximum (127)
    0x75, 0x08,        //     Report Size (8)
    0x95, 0x03,        //     Report Count (3)
    0x81, 0x06,        //     Input (Data, Var, Rel)
    0xC0,              //   End Collection
    0xC0,              // End Collection

    // ======================== Report ID 2: Keyboard =======================
    0x05, 0x01,        // Usage Page (Generic Desktop)
    0x09, 0x06,        // Usage (Keyboard)
    0xA1, 0x01,        // Collection (Application)
    0x85, 0x02,        //   Report ID (2)
    0x05, 0x07,        //   Usage Page (Key Codes)
    0x19, 0xE0,        //   Usage Minimum (224)
    0x29, 0xE7,        //   Usage Maximum (231)
    0x15, 0x00,        //   Logical Minimum (0)
    0x25, 0x01,        //   Logical Maximum (1)
    0x75, 0x01,        //   Report Size (1)
    0x95, 0x08,        //   Report Count (8)
    0x81, 0x02,        //   Input (Data, Var, Abs)
    0x95, 0x01,        //   Report Count (1)
    0x75, 0x08,        //   Report Size (8)
    0x81, 0x01,        //   Input (Const)
    0x95, 0x06,        //   Report Count (6)
    0x75, 0x08,        //   Report Size (8)
    0x15, 0x00,        //   Logical Minimum (0)
    0x25, 0xE7,        //   Logical Maximum (231)
    0x05, 0x07,        //   Usage Page (Key Codes)
    0x19, 0x00,        //   Usage Minimum (0)
    0x29, 0xE7,        //   Usage Maximum (231)
    0x81, 0x00,        //   Input (Data, Array)
    0xC0,              // End Collection

    // ==================== Report ID 3: Consumer Control ===================
    0x05, 0x0C,        // Usage Page (Consumer)
    0x09, 0x01,        // Usage (Consumer Control)
    0xA1, 0x01,        // Collection (Application)
    0x85, 0x03,        //   Report ID (3)
    0x15, 0x00,        //   Logical Minimum (0)
    0x26, 0xFF, 0x03,  //   Logical Maximum (1023)
    0x19, 0x00,        //   Usage Minimum (0)
    0x2A, 0xFF, 0x03,  //   Usage Maximum (1023)
    0x75, 0x10,        //   Report Size (16)
    0x95, 0x01,        //   Report Count (1)
    0x81, 0x00,        //   Input (Data, Array)
    0xC0               // End Collection
};

static const uint8_t REPORT_MAP_GAMEPAD[] = {
    // ======================== Report ID 1: Gamepad ========================
    0x05, 0x01,        // Usage Page (Generic Desktop)
    0x09, 0x05,        // Usage (Game Pad)
    0xA1, 0x01,        // Collection (Application)
    0x85, 0x01,        //   Report ID (1)
    // 16 Buttons
    0x05, 0x09,        //   Usage Page (Button)
    0x19, 0x01,        //   Usage Minimum (Button 1)
    0x29, 0x10,        //   Usage Maximum (Button 16)
    0x15, 0x00,        //   Logical Minimum (0)
    0x25, 0x01,        //   Logical Maximum (1)
    0x75, 0x01,        //   Report Size (1)
    0x95, 0x10,        //   Report Count (16)
    0x81, 0x02,        //   Input (Data, Var, Abs)
    // Hat switch (D-Pad, 4 bits) + 4-bit padding
    0x05, 0x01,        //   Usage Page (Generic Desktop)
    0x09, 0x39,        //   Usage (Hat switch)
    0x15, 0x01,        //   Logical Minimum (1)
    0x25, 0x08,        //   Logical Maximum (8)
    0x35, 0x00,        //   Physical Minimum (0)
    0x46, 0x3B, 0x01,  //   Physical Maximum (315)
    0x65, 0x14,        //   Unit (Degrees)
    0x75, 0x04,        //   Report Size (4)
    0x95, 0x01,        //   Report Count (1)
    0x81, 0x42,        //   Input (Data, Var, Abs, Null)
    0x75, 0x04,        //   Report Size (4)
    0x95, 0x01,        //   Report Count (1)
    0x81, 0x03,        //   Input (Const, Var, Abs)
    // Reset Global Physical/Unit items
    0x35, 0x00,        //   Physical Minimum (0)
    0x45, 0x00,        //   Physical Maximum (0)
    0x65, 0x00,        //   Unit (None)
    // 4 Axes: X, Y, Z (RX), Rz (RY)
    0x05, 0x01,        //   Usage Page (Generic Desktop)
    0x09, 0x30,        //   Usage (X)
    0x09, 0x31,        //   Usage (Y)
    0x09, 0x32,        //   Usage (Z)
    0x09, 0x35,        //   Usage (Rz)
    0x15, 0x81,        //   Logical Minimum (-127)
    0x25, 0x7F,        //   Logical Maximum (127)
    0x75, 0x08,        //   Report Size (8)
    0x95, 0x04,        //   Report Count (4)
    0x81, 0x02,        //   Input (Data, Var, Abs)
    0xC0               // End Collection
};

class BleServerCallbacks : public NimBLEServerCallbacks {
    void onConnect(NimBLEServer* pServer, NimBLEConnInfo& connInfo) override {
        sConnected = true;
        sPairingMode = false;
    }
    void onDisconnect(NimBLEServer* pServer, NimBLEConnInfo& connInfo, int reason) override {
        sConnected = false;
        NimBLEDevice::startAdvertising();
    }
};

static uint8_t dpadMaskToHat(uint8_t mask) {
    // bit0=Up, bit1=Right, bit2=Down, bit3=Left
    bool u = mask & 0x01;
    bool r = mask & 0x02;
    bool d = mask & 0x04;
    bool l = mask & 0x08;
    if (u && r) return 2;
    if (r && d) return 4;
    if (d && l) return 6;
    if (l && u) return 8;
    if (u) return 1;
    if (r) return 3;
    if (d) return 5;
    if (l) return 7;
    return 0; // null / center
}

static uint16_t consumerCodeToUsage(uint16_t code) {
    switch (code) {
        case 1: return 0x00CD; // Play/Pause
        case 2: return 0x00B5; // Next Track
        case 3: return 0x00B6; // Prev Track
        case 4: return 0x00E9; // Volume Up
        case 5: return 0x00EA; // Volume Down
        case 6: return 0x00E2; // Mute
        case 7: return 0x0223; // AC Home
        case 8: return 0x0224; // AC Back
        default: return 0;
    }
}

void CompositeBleHid::begin(const char* deviceName, bool enterPairingMode) {
    NimBLEDevice::init(deviceName);
    NimBLEDevice::setSecurityAuth(true, false, true);

    if (enterPairingMode) {
        NimBLEDevice::deleteAllBonds();
        sPairingMode = true;
    } else {
        sPairingMode = (NimBLEDevice::getNumBonds() == 0);
    }

    sServer = NimBLEDevice::createServer();
    sServer->setCallbacks(new BleServerCallbacks());

    // HID Service #1: Mouse + Keyboard + Consumer
    sHid = new NimBLEHIDDevice(sServer);
    sInputMouse   = sHid->getInputReport(1);
    sInputKeybd   = sHid->getInputReport(2);
    sInputConsum  = sHid->getInputReport(3);

    sHid->setManufacturer("PicoSwitch");
    sHid->setPnp(0x02, 0xE502, 0xA111, 0x0110);
    sHid->setHidInfo(0x00, 0x01);
    sHid->setReportMap((uint8_t*)REPORT_MAP_DESKTOP, sizeof(REPORT_MAP_DESKTOP));
    sHid->setBatteryLevel(100);

    // HID Service #2: Dedicated Gamepad (so OS binds both Mouse/KB and Gamepad drivers)
    NimBLEService* gpSvc = sServer->createService(NimBLEUUID((uint16_t)0x1812));
    uint8_t hidInfoVal[4] = {0x11, 0x01, 0x00, 0x01};
    gpSvc->createCharacteristic(NimBLEUUID((uint16_t)0x2A4A), NIMBLE_PROPERTY::READ)->setValue(hidInfoVal, 4);
    gpSvc->createCharacteristic(NimBLEUUID((uint16_t)0x2A4B), NIMBLE_PROPERTY::READ)->setValue(REPORT_MAP_GAMEPAD, sizeof(REPORT_MAP_GAMEPAD));
    gpSvc->createCharacteristic(NimBLEUUID((uint16_t)0x2A4C), NIMBLE_PROPERTY::WRITE_NR);
    uint8_t protoVal = 0x01;
    gpSvc->createCharacteristic(NimBLEUUID((uint16_t)0x2A4E), NIMBLE_PROPERTY::WRITE_NR | NIMBLE_PROPERTY::READ)->setValue(&protoVal, 1);

    sInputGamepad = gpSvc->createCharacteristic(
        NimBLEUUID((uint16_t)0x2A4D),
        NIMBLE_PROPERTY::READ | NIMBLE_PROPERTY::NOTIFY | NIMBLE_PROPERTY::READ_ENC);
    NimBLEDescriptor* gpRefDsc = sInputGamepad->createDescriptor(
        NimBLEUUID((uint16_t)0x2908),
        NIMBLE_PROPERTY::READ | NIMBLE_PROPERTY::READ_ENC);
    uint8_t gpRefVal[2] = {0x01, 0x01};
    gpRefDsc->setValue(gpRefVal, 2);

    sServer->start();

    NimBLEAdvertising* pAdv = NimBLEDevice::getAdvertising();
    pAdv->setAppearance(0x03C0); // Generic HID (Composite Gamepad + Keyboard + Mouse + Consumer)
    pAdv->addServiceUUID(sHid->getHidService()->getUUID());
    pAdv->enableScanResponse(true);
    pAdv->start();
}

bool CompositeBleHid::isConnected() const {
    return sConnected;
}

bool CompositeBleHid::isPairingMode() const {
    return sPairingMode && !sConnected;
}

void CompositeBleHid::clearBonds() {
    NimBLEDevice::deleteAllBonds();
    sPairingMode = true;
}

void CompositeBleHid::setBatteryLevel(uint8_t pct) {
    if (sHid) sHid->setBatteryLevel(constrain(pct, 0, 100));
}

void CompositeBleHid::resetFrame() {
    _gpButtons     = 0;
    _gpDpadMask    = 0;
    _gpLX = _gpLY  = 0;
    _gpRX = _gpRY  = 0;
    _kbMod         = 0;
    memset(_kbKeys, 0, sizeof(_kbKeys));
    _kbKeyCount    = 0;
    _consumerUsage = 0;
    _mouseBtns     = 0;
    _mouseDX       = 0;
    _mouseDY       = 0;
    _mouseWheel    = 0;
}

void CompositeBleHid::applyAction(uint8_t actionType, uint16_t code, uint8_t mod, int8_t mouseSpeed) {
    switch (actionType) {
        case ACT_GAMEPAD_BTN:
            if (code < 16) _gpButtons |= (1 << code);
            break;
        case ACT_GAMEPAD_DPAD:
            if (code >= 1 && code <= 4) _gpDpadMask |= (1 << (code - 1));
            break;
        case ACT_GAMEPAD_LSTICK:
            if (code == 1) _gpLY = -127;
            if (code == 2) _gpLX =  127;
            if (code == 3) _gpLY =  127;
            if (code == 4) _gpLX = -127;
            break;
        case ACT_GAMEPAD_RSTICK:
            if (code == 1) _gpRY = -127;
            if (code == 2) _gpRX =  127;
            if (code == 3) _gpRY =  127;
            if (code == 4) _gpRX = -127;
            break;
        case ACT_KEY:
            _kbMod |= mod;
            if (code > 0 && code <= 0xE7 && _kbKeyCount < 6) {
                bool dup = false;
                for (uint8_t i = 0; i < _kbKeyCount; i++) {
                    if (_kbKeys[i] == (uint8_t)code) dup = true;
                }
                if (!dup) _kbKeys[_kbKeyCount++] = (uint8_t)code;
            }
            break;
        case ACT_MOUSE_BTN:
            _mouseBtns |= (uint8_t)(code & 0x1F);
            break;
        case ACT_MOUSE_MOVE: {
            int8_t sp = constrain((int)mouseSpeed, 1, 30);
            switch (code) {
                case 1: _mouseDY -= sp; break; // Up
                case 2: _mouseDX += sp; break; // Right
                case 3: _mouseDY += sp; break; // Down
                case 4: _mouseDX -= sp; break; // Left
                case 5: _mouseDX -= sp; _mouseDY -= sp; break; // Up-Left
                case 6: _mouseDX += sp; _mouseDY -= sp; break; // Up-Right
                case 7: _mouseDX -= sp; _mouseDY += sp; break; // Dn-Left
                case 8: _mouseDX += sp; _mouseDY += sp; break; // Dn-Right
            }
            break;
        }
        case ACT_MOUSE_SCROLL:
            if (code == 1) _mouseWheel += 1;
            if (code == 2) _mouseWheel -= 1;
            break;
        case ACT_CONSUMER:
            _consumerUsage = consumerCodeToUsage(code);
            break;
        default:
            break;
    }
}

void CompositeBleHid::flushFrame(bool serialBridge) {
    uint8_t hat = dpadMaskToHat(_gpDpadMask);
    if (_gpButtons != _prevGpButtons || hat != _prevGpHat ||
        _gpLX != _prevGpLX || _gpLY != _prevGpLY ||
        _gpRX != _prevGpRX || _gpRY != _prevGpRY) {
        sendGamepadReport(_gpButtons, hat, _gpLX, _gpLY, _gpRX, _gpRY);
        _prevGpButtons = _gpButtons;
        _prevGpHat = hat;
        _prevGpLX = _gpLX; _prevGpLY = _gpLY;
        _prevGpRX = _gpRX; _prevGpRY = _gpRY;
        if (serialBridge) {
            Serial.printf("{\"hid\":\"gamepad\",\"btn\":%u,\"hat\":%u,\"lx\":%d,\"ly\":%d,\"rx\":%d,\"ry\":%d}\n",
                          _gpButtons, hat, _gpLX, _gpLY, _gpRX, _gpRY);
        }
    }

    if (_kbMod != _prevKbMod || memcmp(_kbKeys, _prevKbKeys, 6) != 0) {
        sendKeyboardReport(_kbMod, _kbKeys);
        _prevKbMod = _kbMod;
        memcpy(_prevKbKeys, _kbKeys, 6);
        if (serialBridge) {
            Serial.printf("{\"hid\":\"key\",\"mod\":%u,\"k0\":%u,\"k1\":%u}\n", _kbMod, _kbKeys[0], _kbKeys[1]);
        }
    }

    if (_consumerUsage != _prevConsumer) {
        sendConsumerReport(_consumerUsage);
        _prevConsumer = _consumerUsage;
    }

    bool mouseMoved = (_mouseDX != 0 || _mouseDY != 0 || _mouseWheel != 0);
    uint32_t now = millis();
    if (_mouseBtns != _prevMouseBtns || (mouseMoved && (now - _lastMouseMoveMs >= 16))) {
        sendMouseReport(_mouseBtns, _mouseDX, _mouseDY, _mouseWheel);
        _prevMouseBtns = _mouseBtns;
        if (mouseMoved) _lastMouseMoveMs = now;
        if (serialBridge) {
            Serial.printf("{\"hid\":\"mouse\",\"btn\":%u,\"dx\":%d,\"dy\":%d,\"wh\":%d}\n",
                          _mouseBtns, _mouseDX, _mouseDY, _mouseWheel);
        }
    }
}

void CompositeBleHid::sendMacroStep(const MacroStep& step, bool serialBridge) {
    if (step.kind == MSTEP_DELAY) {
        delay(constrain((int)step.delayMs, 5, 2000));
        return;
    }
    if (step.kind == MSTEP_KEY_TAP) {
        uint8_t k[6] = { (uint8_t)step.code, 0, 0, 0, 0, 0 };
        sendKeyboardReport(step.mod, k);
        delay(20);
        uint8_t z[6] = { 0 };
        sendKeyboardReport(0, z);
        delay(10);
        if (serialBridge) {
            Serial.printf("{\"hid\":\"macro_key\",\"mod\":%u,\"code\":%u}\n", step.mod, step.code);
        }
    } else if (step.kind == MSTEP_GAMEPAD_TAP) {
        uint16_t b = (step.code < 16) ? (1 << step.code) : 0;
        sendGamepadReport(b, 0, 0, 0, 0, 0);
        delay(30);
        sendGamepadReport(0, 0, 0, 0, 0, 0);
        delay(10);
    } else if (step.kind == MSTEP_MOUSE_TAP) {
        sendMouseReport((uint8_t)(step.code & 0x1F), 0, 0, 0);
        delay(25);
        sendMouseReport(0, 0, 0, 0);
        delay(10);
    }
}

void CompositeBleHid::sendGamepadReport(uint16_t buttons, uint8_t hat, int8_t lx, int8_t ly, int8_t rx, int8_t ry) {
    if (!sConnected || !sInputGamepad) return;
    uint8_t report[7] = {
        (uint8_t)(buttons & 0xFF),
        (uint8_t)((buttons >> 8) & 0xFF),
        (uint8_t)(hat & 0x0F),
        (uint8_t)lx,
        (uint8_t)ly,
        (uint8_t)rx,
        (uint8_t)ry
    };
    sInputGamepad->setValue(report, sizeof(report));
    sInputGamepad->notify();
}

void CompositeBleHid::sendKeyboardReport(uint8_t mod, const uint8_t keys[6]) {
    if (!sConnected || !sInputKeybd) return;
    uint8_t report[8] = { mod, 0x00, keys[0], keys[1], keys[2], keys[3], keys[4], keys[5] };
    sInputKeybd->setValue(report, sizeof(report));
    sInputKeybd->notify();
}

void CompositeBleHid::sendConsumerReport(uint16_t usage) {
    if (!sConnected || !sInputConsum) return;
    uint8_t report[2] = { (uint8_t)(usage & 0xFF), (uint8_t)((usage >> 8) & 0xFF) };
    sInputConsum->setValue(report, sizeof(report));
    sInputConsum->notify();
}

void CompositeBleHid::sendMouseReport(uint8_t buttons, int8_t dx, int8_t dy, int8_t wheel) {
    if (!sConnected || !sInputMouse) return;
    uint8_t report[4] = { (uint8_t)(buttons & 0x1F), (uint8_t)dx, (uint8_t)dy, (uint8_t)wheel };
    sInputMouse->setValue(report, sizeof(report));
    sInputMouse->notify();
}
