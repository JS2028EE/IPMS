# Battery Monitoring and Measurement Logic

**Status:** Proposed firmware architecture. This logic has not yet been implemented or validated on the IPMS hardware.

## Purpose

Create stable battery-voltage readings and a useful state-of-charge estimate without allowing individual noisy ADC samples to make the displayed value jump.

## Measurement pipeline

```text
Battery input
    |
Voltage divider + RC capacitor
    |
ESP32-C3 ADC
    |
Repeated samples
    |
Fast filtering (median / average)
    |
Rolling measurement window
    |
Slower verification and trend check
    |
Voltage display + estimated state of charge
```

## Layer 1 — Fast measurement

- Sample the ADC continuously or at a defined interval.
- Start with one sample per second for the initial software prototype.
- Keep a bounded rolling buffer; do not store samples forever.
- Use a median to reduce the influence of occasional outliers.
- Use an average when a mean value over a stable sample set is useful.
- The mode is generally less useful for analog voltage because exact readings may rarely repeat.
- Convert ADC-node voltage back to source voltage using the measured divider ratio.

For a divider:

`V_{SOURCE} = V_{ADC} × (R_1+R_2)/R_2`

Use actual resistor values where possible. Calibration against a reliable meter is still required.

## Layer 2 — Slower verification

- Group filtered measurements into time windows, initially 30 or 60 seconds.
- Calculate a representative value for each window, such as the median.
- Compare the current window with the previous window.
- Ignore isolated small changes that do not persist.
- Confirm meaningful changes across consecutive windows before changing a displayed status.
- Keep the live voltage reading separate from the slower verified status.

The 30–60 second interval is a starting design idea, not a finalized requirement. The correct interval depends on how quickly the monitored supply is expected to change.

## Voltage and battery percentage

Battery voltage is a measurement; percentage is an estimate.

A voltage-to-state-of-charge estimate must be based on the actual battery chemistry, cell count, manufacturer discharge curve, load, temperature, and rest conditions. Do not use one generic voltage-percentage table for every battery.

The display should distinguish:
- Measured battery voltage.
- Estimated state of charge (SoC).
- Measurement validity / sensor fault state.

For better SoC accuracy, evaluate a suitable fuel-gauge IC or coulomb-counting method after the battery is identified.

## Stability and fault handling

- Use hysteresis or a deadband for displayed status changes.
- Detect ADC saturation and out-of-range readings.
- Detect an open or disconnected sensing wire where practical.
- Do not treat a floating ADC input as a valid battery measurement.
- Preserve raw samples for debugging during development.
- Do not let the ESP32 be the only controller responsible for essential source switching.

## Validation plan

1. Verify the analog divider and ADC input range.
2. Compare reconstructed voltage against a reliable meter at several points.
3. Record raw samples and filtered results.
4. Test repeatability with and without the RC capacitor.
5. Test slow voltage changes and brief disturbances using a safe, current-limited low-voltage source.
6. Select battery-specific SoC mapping only after the battery model and chemistry are confirmed.

## Design principle

The capacitor provides analog filtering before conversion. Firmware filtering and time-window verification provide additional digital stability. Neither replaces correct wiring, safe voltage scaling, ADC calibration, or hardware protection.
