# Hardware & Wiring Guide

## Board

- **Microcontroller**: Unexpected Maker **TinyPICO** (`ESP32-PICO-D4`, rev v1.0, 4MB Flash)
- **USB-to-UART**: Silicon Labs **CP2104** (`0x10C4:0xEA60`)
- **Onboard RGB LED**: Built-in **APA102 (DotStar)**

> **Note on USB**: Because the original TinyPICO uses a CP2104 USB-to-serial bridge rather than native USB OTG, it operates as a **Bluetooth LE HID** controller (and Wi-Fi config portal). An optional **USB Serial JSON Bridge** setting is available in the portal if you want to read switch events over USB serial on a computer.

---

## GPIO Pinout

All buttons and 3.5mm jacks are wired **active-LOW to GND** using internal `INPUT_PULLUP` resistors.

| Function | ESP32 GPIO | Notes |
| :--- | :---: | :--- |
| **Setup / Power Button** | `33` | `RTC_GPIO8` — supports `ext0` deep-sleep wakeup |
| **Paddle 1** | `32` | Built-in paddle button |
| **Paddle 2** | `26` | Built-in paddle button |
| **3.5mm Jack 1** | `4` | External adaptive switch |
| **3.5mm Jack 2** | `14` | External adaptive switch |
| **3.5mm Jack 3** | `15` | External adaptive switch *(avoid holding closed during boot)* |
| **3.5mm Jack 4** | `27` | External adaptive switch |
| **DotStar Data** | `2` | Onboard APA102 |
| **DotStar Clock** | `12` | Onboard APA102 |
| **DotStar Power** | `13` | Driven HIGH when awake, LOW in deep sleep |
| **Battery Voltage** | `35` | Input-only (`160k / 442k` divider for LiPo sense) |
| **Battery Charge** | `34` | Input-only (`MCP73831 STAT`) |

---

## 3.5mm Jack Wiring

Standard adaptive switches use a **3.5mm mono (TS) plug**:
- **Tip** → GPIO pin (`4`, `14`, `15`, or `27`)
- **Sleeve** → `GND`

When the switch is pressed, it shorts Tip to Sleeve (pulling the GPIO to `GND`).

---

## Firmware Architecture

- [platformio.ini](../platformio.ini) — PlatformIO environment (`board = tinypico`, `huge_app.csv` partition table, `NimBLE-Arduino`, `ArduinoJson`)
- [src/pins.h](../src/pins.h) — Pin definitions
- [src/dotstar.h](../src/dotstar.h) — Bit-banged APA102 driver + HSV rainbow helper
- [src/config.h](../src/config.h) / [src/config.cpp](../src/config.cpp) — 4-profile configuration stored in `LittleFS` (`/config.json`)
- [src/ble_hid.h](../src/ble_hid.h) / [src/ble_hid.cpp](../src/ble_hid.cpp) — Dual-service BLE HID (`0x1812` Mouse/Keyboard/Consumer + `0x1812` Gamepad)
- [src/portal.h](../src/portal.h) / [src/portal.cpp](../src/portal.cpp) / [src/portal_ui.h](../src/portal_ui.h) — Wi-Fi SoftAP, DNS captive portal, and mobile web UI
- [src/main.cpp](../src/main.cpp) — Debounce, behavior engine, Setup/Power state machine, and LED controller
