# Future Experiments and Validation Roadmap

This roadmap contains planned work only. A planned experiment is not evidence that the feature has been implemented.

## Experiment 06 — Bench-supply input-voltage sweep

**Goal:** Test whether the ADC and divider correctly track several known low-voltage input levels.

Before starting:
- Confirm the exact bench-supply terminals and output wiring.
- Keep the ESP32-C3 powered through USB unless its board power path is verified.
- Confirm the common-ground arrangement.
- Turn supply output off before changing wires.
- Keep the ADC node within the verified GPIO input range.
- Do not connect 5 V directly to GPIO0.

For each point, record:
- Supply voltage setting.
- Supply CV/CC state.
- Displayed current.
- Divider resistor values.
- Capacitor present/absent.
- ADC raw sample count, mean, min, max, and standard deviation.
- ADC-reported millivolts.
- Reconstructed input voltage.
- Any anomalies.

A current-limit setting is not the same as actual load current. Do not raise the current limit in steps merely to make ADC readings appear.

## Experiment 07 — Repeated capacitor A/B characterization

**Goal:** Determine whether the observed filtering improvement repeats.

Method:
1. Keep the source, divider, wiring, sample count, and timing unchanged.
2. Record multiple runs without the capacitor.
3. Record multiple runs with the 100 nF capacitor.
4. Alternate the order to reduce time/order bias.
5. Compare mean, minimum, maximum, range, and standard deviation.

## Experiment 08 — ADC calibration and error characterization

**Goal:** Establish measurement accuracy against a known reference.

Requirements:
- Use a working calibrated meter or known reference source.
- Select several voltages inside the verified ADC operating range.
- Avoid saturated ADC readings.
- Compare reference voltage, ADC voltage, reconstructed input, and error.
- Determine whether a software correction factor or calibration curve is justified.

## Experiment 09 — Divider loading and resistor tolerance

**Goal:** Understand how resistor tolerance, ADC input loading, and divider impedance affect the result.

Compare measured divider output against ideal calculation using the actual resistor values where known. Investigate whether lower resistor values or a buffer are required for the final measurement rate and accuracy.

## Experiment 10 — Power-up, disconnection, and fault behavior

**Goal:** Verify what the monitoring circuit reports during startup, loss of input, and disconnected sensing leads. Design fault detection so a disconnected wire is not mistaken for a valid low battery reading.

## Experiment 11 — Hardware voltage-threshold decision

**Goal:** Evaluate comparator-based voltage detection and hysteresis after the sensing front end is validated. Choose thresholds only after selecting the battery chemistry and reviewing manufacturer data.

## Experiment 12 — Source-switching prototype

**Goal:** Develop and validate a hardware switching stage, including reverse-current prevention, voltage drop, thermal behavior, and safe fault response. Component selection depends on the final voltage/current requirements.

## Experiment 13 — Output verification and ESP32 telemetry

**Goal:** Add independent output sensing and ESP32-C3 reporting. Confirm that power-source selection remains functional if the ESP32 resets or is disconnected.

## Experiment 14 — PCB design and validation

**Goal:** Transfer a proven breadboard design into KiCad, check footprints and pinouts, review power/ground routing, add test points, inspect clearances, and validate the assembled PCB against the breadboard measurements.

## Completion criteria

An experiment is complete only when the setup, calculations, raw readings, analysis, conclusion, and limitations are recorded. The full IPMS should not be called complete until hardware switching, fault handling, and output verification have been tested under defined conditions.
