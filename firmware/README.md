# Firmware Notes

Firmware in this folder records the ESP32-C3 sketches used or proposed during IPMS measurement experiments.

## Board and development setup

- Board: Tenstar Robot ESP32-C3 Super Mini.
- IDE: Arduino IDE.
- Serial baud rate: 115200.
- GPIO0 was used as ADC pin 0 in the reported test sketch; verify the exact board pin mapping before wiring.
- The selected ADC attenuation and the ADC's measurable range must be checked against the exact ESP32-C3 and board documentation.

## Sketches

| File | Purpose | Status |
|---|---|---|
| `adc_gpio0_diagnostic.ino` | Check serial output and inspect raw/millivolt ADC readings | Used during baseline testing |
| `voltage_divider_5v_2to1.ino` | Read the proposed 5 V divider made from two 10 kΩ resistors and reconstruct source voltage | Proposed; do not connect until the 2.50 V ADC node is verified within range |

## Important

The divider ratio in firmware must match the physical resistor network:

`V_SOURCE = V_ADC × (R1 + R2) / R2`

For two equal 10 kΩ resistors, the multiplier is 2.0. A different divider requires a different multiplier. Firmware cannot make an electrically unsafe ADC voltage safe.
