# Experiment Index

Experiments are kept separate so each result has a clear objective, circuit, setup, data, analysis, and conclusion.

| ID | Experiment | Status |
|---|---|---|
| 01 | Basic resistor voltage divider | Theory/calculations completed |
| 01B | Divider scaling options for ESP32-C3 ADC | Proposed calculations; final ratio requires ADC-range verification |
| 02 | ESP32-C3 USB serial communication and GPIO0 ADC baseline | Serial verified; floating, grounded, and saturated-input observations recorded |
| 03 | ADC stability with and without 100 nF capacitor | Preliminary A/B comparison completed using the 3V3-powered equal-resistor divider |
| 04 | Bench-supply observations and test setup | Initial observations recorded; supply wiring/current interpretation unresolved |
| 05 | 5 V filtered voltage divider | Calculations recorded; physical test not yet completed |
| 06 | Bench-supply input-voltage sweep | Planned |
| 07 | Repeated capacitor A/B characterization | Planned |
| 08 | ADC calibration and error characterization | Planned |
| 09 | Divider loading and resistor tolerance | Planned |
| 10 | Power-up, disconnection, and fault behavior | Planned |
| 11 | Hardware voltage-threshold decision | Planned |
| 12 | Source-switching prototype | Planned |
| 13 | Output verification and ESP32 telemetry | Planned |
| 14 | PCB design and validation | Planned |

## Experiment record template

Each new experiment should contain:

1. **Title and ID**
2. **Objective**
3. **Why it matters to IPMS**
4. **Circuit description and schematic**
5. **Parts list and exact values**
6. **Theory and calculations**
7. **Equipment and firmware**
8. **Wiring and test conditions**
9. **Raw measurements**
10. **Analysis**
11. **Conclusion**
12. **Limitations and uncertainties**
13. **Photos / schematic / firmware references**
14. **Next experiment**

## Record integrity

Do not delete unexpected readings. Mark them as anomalous and explain the test conditions. Do not convert a current-limit setting into an actual current measurement. Keep proposed designs separate from tested circuits.
