// IPMS proposed 5 V divider monitor.
// Divider: 5 V -> 10 kΩ -> ADC node -> 10 kΩ -> GND.
// 100 nF capacitor: ADC node to GND.
// Theoretical divider ratio: 2.0.
//
// SAFETY: This proposed divider produces 2.50 V at the ADC node for a 5.00 V
// input. Verify the exact ESP32-C3 ADC measurable range, selected attenuation,
// board pin mapping, and actual node voltage before connecting GPIO0.
// Do not connect 5 V directly to an ESP32-C3 GPIO.

const int ADC_PIN = 0;
const float DIVIDER_RATIO = 2.0f;
const int SAMPLE_COUNT = 32;
const int SAMPLE_DELAY_MS = 2;

void setup() {
  Serial.begin(115200);
  delay(2000);

  analogReadResolution(12);
  analogSetPinAttenuation(ADC_PIN, ADC_11db);

  Serial.println();
  Serial.println("IPMS 5 V DIVIDER MONITOR — PROPOSED");
  Serial.println("Divider: 10k upper / 10k lower");
  Serial.println("Expected ratio: 2.00");
  Serial.println("Confirm ADC input range before hardware connection.");
}

void loop() {
  uint32_t totalMilliVolts = 0;

  for (int i = 0; i < SAMPLE_COUNT; i++) {
    totalMilliVolts += analogReadMilliVolts(ADC_PIN);
    delay(SAMPLE_DELAY_MS);
  }

  const float adcMilliVolts =
      static_cast<float>(totalMilliVolts) / SAMPLE_COUNT;
  const float adcVoltage = adcMilliVolts / 1000.0f;
  const float sourceVoltage = adcVoltage * DIVIDER_RATIO;

  Serial.print("ADC:");
  Serial.print(adcVoltage, 3);
  Serial.print("\tSOURCE:");
  Serial.println(sourceVoltage, 3);

  delay(250);
}
