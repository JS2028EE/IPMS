const int ADC_PIN = 0;

void setup() {
  Serial.begin(115200);
  delay(2000);

  analogReadResolution(12);
  analogSetPinAttenuation(ADC_PIN, ADC_11db);

  Serial.println();
  Serial.println("IPMS ESP32-C3 GPIO0 ADC DIAGNOSTIC");
  Serial.println("Raw ADC count and ADC-reported millivolts");
}

void loop() {
  const int raw = analogRead(ADC_PIN);
  const uint32_t millivolts = analogReadMilliVolts(ADC_PIN);

  Serial.print("Raw ADC: ");
  Serial.print(raw);
  Serial.print(" | GPIO0: ");
  Serial.print(millivolts);
  Serial.println(" mV");

  delay(1000);
}
