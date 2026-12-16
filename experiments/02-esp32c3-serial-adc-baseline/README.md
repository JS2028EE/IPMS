# Experiment 02 — ESP32-C3 Serial Communication and GPIO0 ADC Baseline

**Status:** Serial output verified; ADC baseline observations recorded.

## Objective

Verify serial communication first, then investigate GPIO0 ADC behavior under different input conditions.

## Hardware and software

- Board: Tenstar Robot ESP32-C3 Super Mini.
- Arduino IDE board selection used: ESP32C3 Dev Module.
- Serial baud rate: 115200.
- USB CDC On Boot was initially Disabled and changed during troubleshooting.
- Test sketch used `ADC_PIN = 0`, 12-bit ADC resolution, and `ADC_11db` attenuation.
- Serial output included raw ADC count and `analogReadMilliVolts()`.

The board-specific GPIO-to-ADC mapping must be confirmed against the exact board documentation before final wiring.

## Test 2A — Serial diagnostic

A simple sketch initialized Serial and printed a startup message and repeated status text.

**Observation:** Serial text appeared in the Serial Monitor. This confirmed that the board was executing the sketch and that the selected serial path was functioning.

## Test 2B — GPIO0 unconnected / floating

The user observed widely varying raw ADC readings. One reported run included mostly low readings (roughly 0–70 counts) interspersed with much higher readings such as 2889, 3822, 2988, 4095, and 2223. Reported voltage values also jumped, including approximately 2.1–2.97 V on some samples.

A separate run contained mostly raw values from 0 to 28, with occasional reported values up to roughly 49 mV.

**Interpretation:** An unconnected ADC input is floating and has no defined voltage. It can pick up environmental noise and charge coupling. Such readings are not a valid measurement of a power source.

## Test 2C — GPIO0 connected to GND

The user reported mostly:
- Raw ADC: 0.
- Reported voltage: 0 mV.
- Occasional small nonzero readings, including values up to about 49 mV in the supplied sample.

**Interpretation:** The pin responded as expected to ground. Small offsets/noise may be due to ADC offset, measurement resolution, or coupling.

## Test 2D — GPIO0 driven high through a 10 kΩ resistor

The user reported repeated:
- Raw ADC: 4095.
- Reported GPIO0 voltage: 2965 mV.

**Interpretation:** The raw ADC reached its maximum 12-bit code. This is ADC saturation. The millivolt API value in this condition should not be treated as a calibrated measurement of the actual 3V3 rail.

## Important lessons

- A floating input does not have a reliable voltage.
- A stable serial connection does not prove analog measurement accuracy.
- A raw count of 4095 indicates saturation.
- A measurement must be made against a known, valid reference.
- Never drive GPIO0 above the chip's permitted input voltage.

## Limitations

- No calibrated multimeter measurement was available; user reported their multimeter was not working.
- Exact board pin mapping and ADC specifications still require confirmation.
- The 3V3 rail was not independently calibrated.
- The high-input test saturated and cannot be used as a calibration point.

## Next step

Use a known, safely scaled divider voltage within the verified ADC range and compare repeatability with and without a filter capacitor.
