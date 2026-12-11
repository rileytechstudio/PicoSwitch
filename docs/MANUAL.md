# PicoSwitch User Manual

## 1. Controls & Power

The **Setup / Power** button (`GPIO 33`) controls profiles, Wi-Fi configuration, and power:

| State | Action | Result |
| :--- | :--- | :--- |
| **Awake** | **Short press** (< 1.5s) | Cycle active profile (**Yellow → Green → Cyan → Magenta**) |
| **Awake** | **Hold 1.5s** *(LED turns white)* | Toggle **Wi-Fi Captive Portal** (`PicoSwitch-Setup`) ON / OFF |
| **Awake** | **Hold 4.5s** *(LED turns red)* | Enter **Deep Sleep (Power Off)** |
| **Asleep** | **Short press** (< 1.5s) | Returns immediately to deep sleep (prevents accidental wake) |
| **Asleep** | **Hold 1.5s – 9s** | Powers on → 2-second **rainbow cycle** → auto-connects to last device |
| **Asleep** | **Hold 9+ seconds** *(LED blinks blue)* | Powers on → clears old bonds → 2-second **rainbow cycle** → **Pairing Mode** |

---

## 2. RGB Status LED Guide

- **2-Second Rainbow Cycle**: Powering on / waking from deep sleep.
- **Blinking Blue**: **Pairing Mode** (ready to pair a new phone, tablet, or computer).
- **Slow Pulsing Profile Color**: Waiting to auto-connect to your last paired device.
- **Steady Dim Profile Color**: Connected via Bluetooth LE.
- **Bright Flash (Profile Color)**: A paddle or external switch is currently active.
- **Periodic White Flash** *(120ms every 2.5s)*: **Wi-Fi Config Portal** is active (auto-closes after 5 minutes with no connected clients).
- **Periodic Red Blink** *(220ms every 2s)*: **Low Battery** (< 20% LiPo charge).

---

## 3. Default Profiles

You can customize any input on any profile in the Wi-Fi portal. Out of the box:

| Profile | Color | Paddle 1 | Paddle 2 | Jack 1 | Jack 2 | Jack 3 | Jack 4 |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| **1. Yellow** | `#FFFF00` | Gamepad **A** | Gamepad **B** | D-Pad **Left** | D-Pad **Right** | D-Pad **Up** | D-Pad **Down** |
| **2. Green** | `#00FF00` | **Space** | **Enter** | **Left Arrow** | **Right Arrow** | **Up Arrow** | **Down Arrow** |
| **3. Cyan** | `#0078FF` | **Left Click** | **Right Click** | **Mouse Left** | **Mouse Right** | **Mouse Up** | **Mouse Down** |
| **4. Magenta** | `#FF00FF` | **Play/Pause** | **Next Track** | **Vol Down** | **Vol Up** | **Tab** | **Space** |

---

## 4. Configuring via Phone (Wi-Fi Captive Portal)

1. While awake, **hold the Setup button for ~1.5 seconds** (until the LED turns white) and release.
2. On your phone, join the **`PicoSwitch-Setup`** Wi-Fi network (no password).
3. A captive portal window should open automatically. If not, open a browser and go to **`http://192.168.4.1`**.
4. **Live Switch Tester**: Press any paddle or external switch to see it light up in real time.
5. **Select a Profile Tab** (**Yellow**, **Green**, **Cyan**, **Magenta**) and tap **Set Active** if you want to switch to it immediately.
6. For each of the 6 inputs (`Paddle 1`, `Paddle 2`, `Jack 1`–`Jack 4`), choose:
   - **Behavior**:
     - *Momentary (Hold)*: Active while pressed
     - *Toggle (Latch)*: Press once to hold, press again to release
     - *Pulse (One-Shot)*: Sends a brief tap on press
     - *Turbo (Rapid-Fire)*: Repeatedly taps while held
     - *Macro (Sequence)*: Runs up to 8 sequential steps (Key Tap, Gamepad Tap, Mouse Click, Delay)
   - **Action Type & Target**: Gamepad button/D-Pad/Stick, Keyboard key + modifiers, Mouse button/move/scroll, or Media control.
7. Tap **Save & Apply** to store settings to flash (`LittleFS`), then **Done (Exit Wi-Fi)** to turn off the Wi-Fi AP (or it will automatically turn off after **5 minutes** if no device is connected).

---

## 5. Troubleshooting

- **Mouse cursor doesn't appear on iPhone**: iOS requires **Settings → Accessibility → Touch → AssistiveTouch** to be enabled for Bluetooth mice.
- **Device doesn't show updated features after a firmware update**: Bluetooth hosts cache HID descriptors. **Forget `PicoSwitch`** in your device's Bluetooth settings, hold Setup **9+ seconds** from deep sleep (or use **Clear BLE Bonds** in the portal), and re-pair.
- **Reset everything**: Open the Wi-Fi portal → **Device Settings** → **Factory Reset**.
