# Inputs, Test Conditions, and Measurement Records

This folder records test-source conditions and measurement inputs. Keep bench-supply settings separate from actual load current.

## Known test inputs

### Experiment 01 theoretical divider
- Input voltage: 5.0 V.
- R1: 10 kΩ.
- R2: 10 kΩ.
- Calculated divider current: 0.25 mA.
- Calculated output: 2.5 V.

### Experiment 04 ADC stability divider
- Source: ESP32-C3 3V3 output (nominal 3.3 V; not independently measured).
- Upper resistor: 10 kΩ.
- Lower resistor: 10 kΩ.
- Theoretical midpoint: 1.65 V.
- Theoretical divider current: 0.165 mA.
- Capacitor condition: 104 ceramic, 100 nF, from GPIO0 to GND.

## Bench supply notes — not yet validated

The builder reported a supply display in one configuration of approximately 0.130 V, 0.100 A, and 0.013 W, and later reported that readings appeared after changing the current-limit setting to approximately 110 mA.

The exact wiring, supply model, voltage setpoint, CV/CC state, and actual load current for these observations have not yet been confirmed. These are recorded as observations, not as a verified operating requirement.

The current-limit setting does not force the circuit to consume that current. A passive divider made from two 10 kΩ resistors at 3.3 V theoretically draws only 0.165 mA. The apparent 110 mA requirement therefore needs investigation before any conclusion is drawn.

## Required log for future bench-supply tests

| Field | Record |
|---|---|
| Date/time | |
| Supply manufacturer/model | |
| Supply output setting | |
| Current-limit setting | |
| CV or CC indicator | |
| Displayed output current | |
| Exact connected load | |
| ESP32 USB connected? | |
| Supply negative connected to ESP32 GND? | |
| Divider resistor values | |
| Capacitor value/location | |
| ADC raw mean/min/max | |
| ADC-reported voltage | |
| Notes / anomalies | |

## Data integrity

Do not label the current-limit setting as current drawn. Do not infer voltage at GPIO0 from the bench supply display unless the circuit and measurement point are known. Use a verified meter or reference source for calibration when available.
