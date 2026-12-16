# Limitations, Unknowns, and Safe Test Practices

## Current technical limitations

1. The multimeter was reported by the builder as not working, so the 3V3 rail and ADC readings have not been independently verified with a calibrated instrument.
2. A GPIO0 test produced raw ADC 4095, indicating saturation. That data point cannot be used as a linear calibration point.
3. The exact analog pin mapping and ADC characteristics for the Tenstar Robot ESP32-C3 Super Mini should be confirmed from board-specific documentation.
4. Breadboard contact quality, split power rails, and jumper continuity have not been independently inspected.
5. The 100 nF capacitor A/B result is preliminary; the sample counts differed and tests were sequential.
6. The ADC measurement function's absolute accuracy has not been characterized.
7. The bench supply's apparent need for a 110 mA current-limit setting is unresolved. No minimum operating current has been established.
8. Battery chemistry, safe cutoff thresholds, charge/discharge limits, and protection strategy are not finalized.
9. No complete power-switching stage or validated IPMS PCB is documented as built.
10. The proposed 5 V divider using two 10 kΩ resistors produces a theoretical ADC-node voltage of 2.50 V. This is near the upper end of the ESP32-C3 ADC measurement range at high attenuation; exact chip/board specifications and ADC configuration must be checked before connection.
11. Battery voltage is not itself a percentage. Any state-of-charge value requires a battery-specific estimate and calibration approach.

## Current/limit terminology

- **Voltage setting:** target voltage in CV regulation.
- **Current limit:** maximum current the supply allows before it enters CC regulation.
- **Actual current:** current drawn by the connected load.
- **CV:** constant-voltage regulation.
- **CC:** constant-current regulation because the current limit is active.

For a passive 3.3 V divider made from two 10 kΩ resistors:

`I=3.3V/20kΩ=0.165mA`

For the earlier proposed 5 V divider with 20 kΩ upper resistance and 10 kΩ lower resistance:

`I=5V/30kΩ≈0.167mA`

For the current Experiment 05 proposal with two 10 kΩ resistors across 5 V:

`I=5V/20kΩ=0.25mA`

A 10 mA current limit should be ample for any of these passive dividers by themselves. If the supply appears to require a much higher limit, verify what else is connected, whether the ESP32 is USB-powered, the supply's CV/CC state, and the actual wiring. Do not keep increasing the current limit to force readings.

**Important:** The current limit protects against excessive supply current; it does not establish a safe ADC voltage. ADC voltage range, absolute-maximum pin voltage, and current limit are separate specifications.

## Safe bench practices

- Disable the supply output before changing wiring.
- Keep the ESP32-C3 USB-powered during the passive divider test unless the board's power path has been verified.
- Do not connect USB and external power to board power pins simultaneously unless the board design explicitly supports it.
- Never apply 5 V directly to GPIO0.
- Before connecting the Experiment 05 divider output to the ADC, verify that 2.50 V is within the documented measurement range for the selected ADC attenuation and leaves suitable headroom. Measure the divider node first.
- Use a common ground for non-isolated voltage sensing.
- Check breadboard rail continuity; some rails are split.
- A capacitor can reduce some signal variation but cannot repair a loose connection, incorrect breadboard row, wrong pin, or missing ground.
- Confirm the voltage rating and polarity of any polarized capacitor before use.
- Use low-voltage, current-limited test conditions while learning and validating the circuit.

## Measurement integrity

Keep raw observations, including unexpected values. Label readings as:
- **Observed:** directly reported by instrument/software.
- **Calculated:** derived from stated inputs.
- **Interpreted:** likely explanation, not yet proven.
- **Planned:** future test or design proposal.

Do not claim calibration, safety validation, or final performance without supporting measurements.
