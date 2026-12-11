# PicoSwitch

A compact, open-source Bluetooth LE adaptive switch hub inspired by the Xbox Adaptive Controller (XAC), built on the **Unexpected Maker TinyPICO** (`ESP32-PICO-D4`).

It features **2 built-in paddle buttons**, **4 × 3.5mm adaptive switch jacks**, a **Setup/Power button**, an **onboard RGB status LED**, and a **mobile-friendly Wi-Fi captive portal** for mapping any input to Gamepad, Keyboard, Mouse, Media, or multi-step Macros.

---

## Features

- **Composite Dual-Service BLE HID**:
  - **Gamepad**: 16 buttons, D-Pad (Hat switch), Left & Right analog sticks
  - **Keyboard (Joy-to-Key)**: Full HID keys + `Ctrl` / `Shift` / `Alt` / `Win-Cmd` modifiers
  - **Mouse**: Left/Right/Middle/Back/Forward clicks, smooth directional movement, and scroll wheel
  - **Media / Consumer**: Play/Pause, Next, Previous, Volume Up/Down, Mute, Home, Back
- **4 Independent Color Profiles**: **Orange**, **Green**, **Purple**, and **Yellow**
- **5 Switch Behaviors**: Momentary (Hold), Toggle (Latch), Pulse (One-Shot), Turbo (Rapid-Fire), and 8-step **Macros**
- **Phone Captive Portal (`PicoSwitch-Setup`)**: Configure everything from your phone without installing an app, with a **Live Switch Tester**
- **Smart Power & Pairing**: Deep sleep power-off, long-press wake with a 2-second rainbow indicator, auto-reconnect to last bonded device, and 9+ second Pairing Mode

---

## Documentation

- [User Manual](docs/MANUAL.md) — Controls, LED codes, Bluetooth pairing, Wi-Fi portal, and troubleshooting
- [Hardware & Wiring Guide](docs/HARDWARE.md) — TinyPICO pinout, 3.5mm jack wiring, and flashing instructions

---

## Quick Start

1. **Power On**: Connect USB or wake from deep sleep by holding the **Setup button** for **1.5+ seconds** (LED plays a 2-second rainbow cycle).
2. **Pair**: On first boot (blinking blue LED), pair with **`PicoSwitch`** in your phone/computer Bluetooth settings.
3. **Configure**: Hold the **Setup button** for **1.5 seconds** (until LED turns cyan) to start the **`PicoSwitch-Setup`** Wi-Fi network, connect with your phone, and open `http://192.168.4.1` if the portal doesn't pop up automatically.
4. **Switch Profiles**: Short-press the **Setup button** to cycle between **Orange**, **Green**, **Purple**, and **Yellow**.

---

## Building & Flashing

Built with [PlatformIO](https://platformio.org/):

```bash
pio run -t upload
```
