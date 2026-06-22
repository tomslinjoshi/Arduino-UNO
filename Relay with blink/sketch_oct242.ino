// Interfacing Relay with Blynk using ESP32
#define BLYNK_TEMPLATE_ID "YourTemplateID"
#define BLYNK_DEVICE_NAME "RelayControl"
#define BLYNK_AUTH_TOKEN "YourAuthToken"

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>

char auth[] = BLYNK_AUTH_TOKEN; 
char ssid[] = "YourWiFiName";     
char pass[] = "YourWiFiPassword";  

#define RELAY_PIN 26  

BLYNK_WRITE(V0) {
  int relayState = param.asInt();
  digitalWrite(RELAY_PIN, relayState);
}

void setup() {
  Serial.begin(115200);
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, LOW);
  Blynk.begin(auth, ssid, pass);
  Serial.println("Blynk Relay Control Started...");
}

void loop() {
  Blynk.run();
}

