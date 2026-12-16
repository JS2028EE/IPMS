# Experiment Index

Experiments are kept separate so each result has a clear objective, circuit, setup, data, analysis, and conclusion.

| ID | Experiment | Status |
|---|---|---|
| 01 | Basic resistor voltage divider | Theory/calculations completed |
| 01B | Divider scaling for ESP32-C3 ADC | Proposed calculation; not yet fully validated as a 5 V input test |
| 02 | ESP32-C3 USB serial communication | Serial output verified |
| 03 | GPIO0 ADC baseline behavior | Grounded/floating/high-input observations recorded |
| 04 | ADC stability with and without 100 nF capacitor | Preliminary A/B comparison completed |
| 05 | Bench-supply input-voltage sweep | Planned; wiring and current observations need verification |
| 06 | Repeated RC filter A/B characterization | Planned |
| 07 | ADC calibration and error characterization | Planned |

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
