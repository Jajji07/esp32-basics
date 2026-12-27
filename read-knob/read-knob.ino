// Averages a potentiometer reading and prints the raw value and millivolts.
const int POT = 1;  // GPIO1
const int SAMPLES = 16;

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);
}

void loop() {
  long raw = 0;
  long mv = 0;
  for (int i = 0; i < SAMPLES; i++) {
    raw += analogRead(POT);
    mv += analogReadMilliVolts(POT);
  }
  Serial.printf("raw %ld, %ld mV\n", raw / SAMPLES, mv / SAMPLES);
  delay(200);
}
