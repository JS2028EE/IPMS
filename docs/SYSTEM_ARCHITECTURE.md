# Planned System Architecture

> This is a functional architecture proposal. The blocks below are not all built or tested yet.

## 1. High-level block diagram

```text
 PRIMARY SOURCE ──> Voltage sensing ──┐
                                      │
                                      v
                               Hardware decision
                                      │
 BACKUP SOURCE ───> Voltage sensing ──┘
                                      │
                                      v
                              Power switching stage
                                      │
                                      v
                                  SYSTEM OUTPUT
                                      │
                                      v
                              Output voltage sensing

 Voltage sensing + status signals ──> ESP32-C3 monitoring
                                      ├─ Serial diagnostics
                                      ├─ Display / logging (planned)
                                      └─ Wireless telemetry (planned)
```

## 2. Functional blocks

### A. Input sources

- Primary power source.
- Backup power source.
- Each source must be characterized for nominal voltage, operating range, maximum current, chemistry (if a battery), protection requirements, and connector polarity.

### B. Voltage-sensing network

A resistor divider can scale a source voltage for a comparator or ADC. The resistor values must be selected using the maximum possible source voltage, input impedance, tolerance, power dissipation, and required measurement accuracy.

The current breadboard experiment is only a learning prototype. It is not yet a validated battery-monitoring front end.

### C. Hardware decision logic

Comparators and associated logic are intended to evaluate the source conditions. Hysteresis or a latch may be needed to prevent rapid source switching when voltage is near a threshold. Thresholds must come from the selected source chemistry and its manufacturer's specifications, not from generic example values.

### D. Power-switching stage

A suitable MOSFET arrangement or appropriately rated relay may be evaluated. Selection depends on voltage, continuous and peak current, conduction loss, thermal behavior, isolation needs, failure modes, and prevention of reverse current/back-feed.

No switching topology or component has been finalized.

### E. Output verification

A separate sensing path should confirm that the output is present and within the expected range after a source-selection event. A command to switch is not proof that the output is healthy.

### F. ESP32-C3 monitoring

The ESP32-C3 may:
- Read scaled analog voltages.
- Read hardware status/fault outputs.
- Log or display measurements.
- Provide optional wireless telemetry.

The system's essential source-selection function should remain operational if the ESP32 is disconnected, rebooting, or running faulty firmware.

### G. Measurement filtering and software verification

The proposed measurement path has two filtering layers:

1. **Analog layer:** a resistor divider scales the source voltage. A capacitor from the ADC node to ground provides an RC low-pass filter.
2. **Digital layer:** the ESP32-C3 collects repeated ADC samples, uses a median or average as appropriate, and keeps a bounded rolling buffer.

A slower verification layer may compare representative values over 30- or 60-second windows. These are initial design intervals, not finalized requirements. The live voltage reading should remain distinguishable from a slower verified status.

Battery voltage is not automatically battery percentage. State-of-charge estimation must use the selected battery chemistry and cell count, manufacturer discharge data, and relevant operating conditions. A suitable fuel-gauge IC or coulomb-counting approach may be evaluated if greater SoC accuracy is required.

See [Battery Monitoring and Measurement Logic](BATTERY_MONITORING_LOGIC.md).

## 3. Electrical interface rules

- Confirm the exact ESP32-C3 board pinout and ADC capabilities before assigning pins.
- Never exceed the chip's permitted GPIO voltage.
- Use common ground for non-isolated voltage measurements.
- Account for ADC attenuation range, calibration, input impedance, sampling behavior, and RC settling.
- Protect sensing inputs against transients and wiring mistakes.
- Do not connect two power sources directly together; the final switching design must prevent unsafe back-feed.
- A bench-supply current limit is a maximum-current setting; it does not set or guarantee a safe ADC input voltage.

## 4. Open architecture decisions

- Battery chemistry and voltage range.
- Source priority and switching thresholds.
- Hysteresis and recovery behavior.
- Switching device and topology.
- Reverse-current protection.
- Maximum load current and thermal requirements.
- Fault response and safe state.
- ADC calibration and measurement error budget.
- Enclosure, connectors, PCB creepage/clearance, and test points.
