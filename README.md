# IPMS — Intelligent Power Management System

An electronics engineering project focused on monitoring multiple power sources, validating supply health, and developing reliable hardware-based power-source management.

> **Project status:** Early prototype and breadboard experimentation. The voltage-measurement chain is being characterized. The complete power-management system is not yet built, calibrated, or validated.

## Project goals

- Monitor primary and backup supply voltages.
- Develop hardware-based source-selection and protection logic.
- Verify that the selected source is actually present at the output.
- Detect undervoltage and other power faults.
- Use an ESP32-C3 for measurement display, logging, and optional wireless telemetry.
- Design a custom PCB after the breadboard circuit has been tested and documented.

The ESP32 is intended for monitoring and telemetry. Essential source-selection behavior should remain functional independently of the microcontroller.

## Repository map

| Path | Purpose |
|---|---|
| `docs/PROJECT_OVERVIEW.md` | Project purpose, scope, status, and design principles |
| `docs/SYSTEM_ARCHITECTURE.md` | Planned functional blocks and signal flow |
| `docs/BATTERY_MONITORING_LOGIC.md` | Proposed ADC filtering, verification, and SoC estimation |
| `experiments/README.md` | Experiment index and documentation standard |
| `experiments/01-voltage-divider/` | Divider theory and calculations |
| `experiments/02-esp32c3-serial-adc-baseline/` | USB serial and GPIO0 baseline tests |
| `experiments/03-adc-rc-filtering/` | 104 capacitor A/B stability experiment |
| `experiments/05-filtered-5v-divider/` | Proposed 5 V divider with 100 nF filtering |
| `firmware/README.md` | ESP32-C3 firmware index and setup notes |
| `firmware/adc_gpio0_diagnostic/` | GPIO0 ADC diagnostic sketch |
| `firmware/voltage_divider_5v_2to1/` | Proposed firmware for the equal-resistor 5 V divider |
| `inputs/README.md` | Test inputs, measurement records, and bench-supply notes |
| `docs/FUTURE_EXPERIMENTS.md` | Planned experiments and validation roadmap |
| `docs/LIMITATIONS_AND_RISKS.md` | Current unknowns, limitations, and safe test practices |

## Current hardware and test setup

- Controller under test: Tenstar Robot ESP32-C3 Super Mini.
- Development environment: Arduino IDE.
- Serial output: 115200 baud.
- ADC test input: GPIO0, configured as ADC pin 0 in the test sketch; verify board-specific pin mapping before hardware changes.
- Breadboard passive components: 10 kΩ resistors and a 104 ceramic capacitor (100 nF).
- USB-C used to power the ESP32-C3 during the divider stability experiment.
- Bench supply observations are recorded separately and are not yet fully characterized.

## Current experimental finding

With two equal 10 kΩ resistors from the board's 3V3 output to ground, the theoretical midpoint is 1.65 V. In one preliminary comparison, a 104-marked ceramic capacitor (100 nF) from GPIO0 to ground reduced the observed voltage range from 45 mV to 3 mV across the two reported sample sets. This is preliminary evidence from sequential samples, not a completed accuracy or noise characterization.

A separate 5 V divider design using two 10 kΩ resistors and a 100 nF capacitor has been calculated but has not yet been physically tested. Its theoretical midpoint is 2.50 V; the ESP32-C3 ADC range must be verified before connection.

## Start here

1. Read [Project overview](docs/PROJECT_OVERVIEW.md).
2. Review the [system architecture](docs/SYSTEM_ARCHITECTURE.md).
3. Open the [experiment index](experiments/README.md).
4. Check [limitations and risks](docs/LIMITATIONS_AND_RISKS.md) before wiring.
5. See [future experiments](docs/FUTURE_EXPERIMENTS.md) for the next validation steps.

## Documentation rules

Every experiment should distinguish:
- **Theory:** calculations and expected behavior.
- **Setup:** exact wiring, component values, supply settings, and firmware.
- **Observations:** raw readings and what was actually seen.
- **Analysis:** calculations based on the observed data.
- **Conclusion:** what the evidence supports—and what it does not.
- **Limitations:** missing instruments, uncertainties, and unresolved questions.

Do not describe a planned feature as implemented, or a preliminary measurement as calibrated.

## Version control

Experiments and design changes should be committed as separate, reviewable updates. Keep raw readings and earlier results so later revisions do not erase the project's development history.
