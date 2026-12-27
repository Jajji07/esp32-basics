// Deep-sleeps until a button is pressed, and counts wake-ups across sleeps.
#include "driver/rtc_io.h"

const gpio_num_t BUTTON = GPIO_NUM_6;  // other leg to GND
RTC_DATA_ATTR int wakeCount = 0;       // kept during deep sleep

void setup() {
  Serial.begin(115200);
  rtc_gpio_deinit(BUTTON);
  pinMode(BUTTON, INPUT_PULLUP);
  delay(1500);

  if (esp_sleep_get_wakeup_cause() == ESP_SLEEP_WAKEUP_EXT0) wakeCount++;
  Serial.printf("Button wake-ups: %d\n", wakeCount);

  while (digitalRead(BUTTON) == LOW) delay(10);  // wait for release
  delay(50);
  Serial.println("Sleeping. Press the button to wake.");
  Serial.flush();

  rtc_gpio_pullup_en(BUTTON);
  rtc_gpio_pulldown_dis(BUTTON);
  esp_sleep_enable_ext0_wakeup(BUTTON, 0);
  esp_deep_sleep_start();
}

void loop() {}
