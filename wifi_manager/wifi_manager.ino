#include <WiFi.h>
#include <WiFiManager.h>

const char* AP_NAME = "BCA188-ESP32-2022-3303";  
const int BOOT_BTN = 0;                   // BOOT button is GPIO 0

WiFiManager wm;                           // global so loop() can reset it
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
