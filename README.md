# ESP32 Wi-Fi Manager

![Board](https://img.shields.io/badge/Board-ESP32%20Dev%20Module-blue)
![IDE](https://img.shields.io/badge/IDE-Arduino%202.3.11-00979D)
![Core](https://img.shields.io/badge/ESP32%20Core-3.3.12-red)
![Library](https://img.shields.io/badge/Library-WiFiManager%20(tzapu)-orange)
![Language](https://img.shields.io/badge/Language-C%2B%2B-blueviolet)
![Wi-Fi](https://img.shields.io/badge/Wi--Fi-2.4%20GHz-green)
![Tasks](https://img.shields.io/badge/Practice%20Tasks-4%2F4%20Done-brightgreen)

**Course:** BCA188

**Name:** Miche Louie B. Acompañado

**Assigned number:** 2022-3303

**Setup network name:** `BCA188-ESP32-2022-3303`

---

## Table of Contents

- [Overview](#overview)
- [Hardware and Software](#hardware-and-software)
- [Code](#code)
- [How It Works](#how-it-works)
- [Results](#results)
- [Screenshots](#screenshots)
- [Why did the board connect to a different network without a code change?](#why-did-the-board-connect-to-a-different-network-without-a-code-change)
- [Files](#files)

---

## Overview

This project uses the **WiFiManager** library (by tzapu) so an ESP32 can join a Wi-Fi network without the network name or password being written in the code. On first start, or after a reset, the board creates its own setup network. The user connects to it with a phone, opens `192.168.4.1`, and enters the Wi-Fi details. The board saves them and connects.

## Hardware and Software

- ESP32 board (ESP32 Dev Module) and USB cable
- Arduino IDE 2.3.11 with ESP32 board support (esp32 by Espressif, core 3.3.12)
- WiFiManager library by tzapu
- Phone and a 2.4 GHz Wi-Fi network (home router) plus a phone hotspot

## Code

```cpp
#include <WiFi.h>
#include <WiFiManager.h>

const char* AP_NAME = "BCA188-ESP32-2022-3303";  // setup network name
const int BOOT_BTN = 0;                          // BOOT button is GPIO 0

WiFiManager wm;                                  // global so loop() can reset it
unsigned long pressStart = 0;

void setup() {
  Serial.begin(115200);
  pinMode(BOOT_BTN, INPUT_PULLUP);

  wm.setConfigPortalTimeout(180);  // restart if setup isn't finished in 3 min

  if (!wm.autoConnect(AP_NAME)) {
    Serial.println("Connection failed");
    delay(3000);
    ESP.restart();
  }

  Serial.println("Connected!");
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());
}

void loop() {
  // Hold BOOT for 3 seconds to clear saved Wi-Fi settings
  if (digitalRead(BOOT_BTN) == LOW) {
    if (pressStart == 0) pressStart = millis();
    if (millis() - pressStart >= 3000) {
      Serial.println("Resetting saved settings...");
      wm.resetSettings();
      delay(500);
      ESP.restart();
    }
  } else {
    pressStart = 0;
  }
}
```

> The BOOT button handling was added for Task 2. The variable is named `BOOT_BTN` because the ESP32 core 3.x already defines `BOOT_PIN`.

## How It Works

1. `autoConnect()` tries the saved network first.
2. If none is saved, or the connection fails, the board starts the access point `BCA188-ESP32-2022-3303` and the setup page at `192.168.4.1`.
3. `setConfigPortalTimeout(180)` ends the setup page after 3 minutes. The board then prints `Connection failed` and restarts, so it never stays stuck.
4. Once connected, the Serial Monitor prints `Connected!` and the board's IP address.

## Results

| Task | What to do | What I observed |
|---|---|---|
| 1. Wrong password | Enter a wrong password on the setup page | After I saved a wrong password for `PLDTHOMEFIBRBu4FY`, the page said it was saving credentials and trying to connect. The Serial Monitor showed `Connecting to NEW AP` and then `[ERROR] Connect to new AP Failed`. The setup portal then timed out after 180 seconds, printed `Connection failed`, and the board restarted. |
| 2. Reset settings | Hold the BOOT button for 3 seconds while the board is running | The Serial Monitor printed `Resetting saved settings...` and `SETTINGS ERASED`. The board restarted, reported `No wifi saved, skipping`, and started its setup network `BCA188-ESP32-2022-3303` at `192.168.4.1`. |
| 3. Change the name | Change the network name, upload, and check the phone's Wi-Fi list | I changed `AP_NAME` to `BCA188-ESP32-2022-3303-TEST` and uploaded. The Serial Monitor showed `StartAP with SSID: BCA188-ESP32-2022-3303-TEST`, so the setup network used the new name. I changed it back afterward. |
| 4. Different network | Reset the board, then connect to the phone hotspot | I reset the board and chose my phone hotspot `Redmi A3` on the setup page. The board connected with no code change and got the IP `10.153.31.152`, which is in a different range from my home network's `192.168.1.94`. |

## Screenshots

**1. Setup page on my phone**

![Setup page on phone](images/setup-page.jpg)

**2. Serial Monitor showing the connected state and IP address**

![Serial Monitor connected](images/serial-monitor.PNG)

## Why did the board connect to a different network without a code change?

The Wi-Fi name and password are not written in the code, because WiFiManager collects them from the setup page at runtime and stores them in the board's flash memory, so choosing a different network changes the connection without re-uploading.

## Files

| File | Description |
|---|---|
| `README.md` | This report |
| `wifi_manager.ino` | Arduino sketch |
| `setup-page.jpg` | Screenshot of the setup page on the phone |
| `serial-monitor.PNG` | Screenshot of the Serial Monitor with the IP address |
