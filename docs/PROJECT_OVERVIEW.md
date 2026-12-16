# Project Overview

## 1. Project identity

**Name:** Intelligent Power Management System (IPMS)

**Domain:** Electrical and electronics engineering; power monitoring, source management, embedded measurement, and hardware validation.

IPMS is a developing project intended to monitor multiple power sources and support reliable selection between a primary and backup source. The current work is focused on learning and validating the measurement fundamentals before designing the full system.

## 2. Problem and motivation

A system using more than one power source needs a dependable way to determine whether a source is available, whether its voltage is within an acceptable range, and whether the selected source is actually powering the output. A controller may display or log information, but it should not be the only thing keeping essential power routing safe.

## 3. Project objectives

1. Measure primary and backup source voltages.
2. Establish thresholds appropriate to the selected battery chemistry and its datasheet.
3. Implement source-selection decisions in hardware.
4. Verify output voltage after switching.
5. Detect faults such as undervoltage or an absent output.
6. Add ESP32-C3 monitoring, display, logging, or wireless telemetry as a secondary layer.
7. Validate the design on a breadboard and then develop a PCB.

## 4. Functional requirements under development

- Voltage sensing for each input.
- Defined voltage thresholds with appropriate hysteresis to prevent rapid switching near a threshold.
- A power-switching stage rated for the actual voltage, current, and fault conditions.
- Prevention of unintended back-feeding between sources.
- Output-voltage verification.
- Defined startup, shutdown, and fault behavior.
- Microcontroller monitoring that does not disable hardware source-selection if the ESP32 resets or is unplugged.

These are design goals, not claims that the features are already implemented.

## 5. Current prototype stage

The current prototype is at the foundational measurement stage:
- A basic resistor voltage divider has been analyzed.
- USB serial output from the ESP32-C3 has been verified.
- GPIO0 ADC behavior has been tested under grounded, floating, and divider-driven conditions.
- A 100 nF capacitor has been compared against no capacitor at the ADC divider midpoint.
- A bench-supply voltage-sweep test is planned but not yet fully validated.

## 6. Current board and tools

- Tenstar Robot ESP32-C3 Super Mini.
- Arduino IDE.
- Solderless breadboard and jumper wires.
- 10 kΩ resistors.
- 104 ceramic capacitor (100 nF).
- Bench power supply (model and exact display interpretation still to be recorded).
- Multimeter currently reported by the builder as not working; independent voltage verification is therefore outstanding.

## 7. Design principles

- Hardware owns essential power switching; firmware provides monitoring and user-facing features.
- Measure first, calculate second, then change one variable at a time.
- Keep raw data and distinguish it from interpretation.
- Verify pinouts and electrical limits against the exact board and component datasheets.
- Use current-limited, low-voltage testing while developing the measurement circuit.
- A breadboard prototype is for functional learning and early validation; the PCB must be independently reviewed and tested.

## 8. Success criteria

The measurement subsystem should:
- Read several known input voltages within the verified ADC input range.
- Produce repeatable results.
- Have a documented calibration method and error estimate.
- Remain stable across repeated tests and reasonable wiring variations.
- Detect invalid or out-of-range inputs safely.

The complete IPMS should additionally demonstrate reliable hardware source selection, output verification, fault behavior, and safe operation under expected load conditions.
