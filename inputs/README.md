# Inputs, Test Conditions, and Measurement Records

This folder records test-source conditions and measurement inputs. Keep bench-supply settings separate from actual load current.

## Known test inputs

### Experiment 01 — theoretical 5 V divider
- Input voltage: 5.0 V.
- R1: 10 kΩ.
- R2: 10 kΩ.
- Calculated divider current: 0.25 mA.
- Calculated output: 2.5 V.

### Experiment 03 — ADC stability divider
- Source: ESP32-C3 3V3 output (nominal 3.3 V; not independently measured).
- Upper resistor: 10 kΩ.
- Lower resistor: 10 kΩ.
- Theoretical midpoint: 1.65 V.
- Theoretical divider current: 0.165 mA.
- Capacitor condition: 104 ceramic, 100 nF, from GPIO0 to GND.

### Experiment 05 — proposed filtered 5 V divider
- Input: 5.0 V nominal.
- R1: 10 kΩ.
- R2: 10 kΩ.
- C1: 100 nF ceramic, marking 104, from ADC node to common ground.
- Calculated divider output: 2.50 V.
- Calculated divider current: 0.25 mA.
- Calculated resistor power: 0.625 mW per resistor.
- Calculated RC time constant: 0.50 ms.
- Calculated cutoff frequency: approximately 318.3 Hz.
- Status: calculation/design proposal only; physical test and ADC-range verification remain outstanding.

## Bench-supply notes — not yet validated

The builder reported a supply display in one configuration of approximately 0.130 V, 0.100 A, and 0.013 W, and later reported that readings appeared after changing the current-limit setting to approximately 110 mA.

The exact wiring, supply model, voltage setpoint, CV/CC state, and actual load current for these observations have not yet been confirmed. These are recorded as observations, not as a verified operating requirement.

The current-limit setting does not force the circuit to consume that current. A passive 5 V divider made from two 10 kΩ resistors theoretically draws only 0.25 mA. A 10 mA current limit is a reasonable initial ceiling for the divider-only test, but it is not an ADC safety limit. If the ESP32 is also powered from the bench supply, its load current is separate and must be considered. Keep the board USB-powered for the initial divider-only test unless its external power path has been verified.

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
