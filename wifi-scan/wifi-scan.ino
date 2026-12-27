// Lists nearby Wi-Fi networks and their signal strength every 10 seconds.
#include <WiFi.h>

void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);
  WiFi.disconnect();
}

void loop() {
  int found = WiFi.scanNetworks();
  Serial.printf("%d networks\n", found);
  for (int i = 0; i < found; i++) {
    Serial.printf("%4d dBm  ch %2d  %s\n", (int)WiFi.RSSI(i), (int)WiFi.channel(i), WiFi.SSID(i).c_str());
  }
  WiFi.scanDelete();
  delay(10000);
}
