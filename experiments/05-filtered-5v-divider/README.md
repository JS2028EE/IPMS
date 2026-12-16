# Experiment 05 — 5 V Filtered Voltage Divider for ESP32-C3 Monitoring

**Status:** Calculations and design proposal recorded. This exact 5 V circuit has not yet been built or measured.

## Objective

Scale a nominal 5 V input with two equal 10 kΩ resistors and add a 100 nF capacitor at the ADC node. Calculate expected voltage, current, resistor power, and RC filter behavior before testing.

## Why the capacitor is included

The 104-marked ceramic capacitor is 100 nF (0.1 µF). Connected from the divider midpoint to ground, it forms a low-pass RC filter. It reduces faster voltage changes at the ADC node and complements software filtering. It does not regulate the voltage or correct wiring errors.

## Components

| Component | Value |
|---|---:|
| Input source | 5.0 V nominal |
| R1 | 10 kΩ |
| R2 | 10 kΩ |
| C1 | 100 nF ceramic (marking 104) |
| Resistor tolerance | Prefer 1% |
| Bench-supply current limit | 10 mA initial ceiling for the passive divider test |

## Circuit

```text
       +5 V
         |
      R1 10 kΩ
         |
         +---------- ADC measurement node
         |                    |
      R2 10 kΩ             C1 100 nF
         |                    |
        GND------------------GND
```

C1 is connected from the ADC node to common ground, in parallel with R2. The source negative, divider ground, and ESP32-C3 ground must share a reference for this non-isolated measurement.

## Calculations

### 1. Total resistance

`R_T = R_1 + R_2 = 10 kΩ + 10 kΩ = 20 kΩ`

### 2. Divider current

`I = V_{IN}/R_T = 5.0 V/20,000 Ω = 0.00025 A`

**Expected divider current: 0.25 mA.**

### 3. Output voltage

`V_{OUT} = V_{IN} × R_2/(R_1+R_2)`

`V_{OUT} = 5.0 × 10k/(10k+10k) = 2.50 V`

**Expected ADC-node voltage: 2.50 V.**

### 4. Voltage drops

`V_{R1} = I × R_1 = 0.25 mA × 10 kΩ = 2.50 V`

`V_{R2} = I × R_2 = 0.25 mA × 10 kΩ = 2.50 V`

### 5. Resistor power

`P = I²R`

For each 10 kΩ resistor:

`P = (0.00025)² × 10,000 = 0.000625 W = 0.625 mW`

### 6. Capacitor time constant

Thevenin resistance at the divider midpoint:

`R_{TH} = R_1 || R_2 = (10k × 10k)/(10k+10k) = 5 kΩ`

`τ = R_{TH}C = 5,000 × 100 nF = 0.0005 s = 0.5 ms`

### 7. Approximate cutoff frequency

`f_c = 1/(2πR_{TH}C)`

`f_c = 1/(2π × 5,000 × 100 nF) ≈ 318.3 Hz`

This is the ideal first-order RC estimate. Real ADC behavior, wiring, capacitor tolerance, and board parasitics can affect measurements.

## Supply and ADC safety notes

- A 10 mA supply current limit is a ceiling, not current forced into the divider. The ideal divider itself draws only 0.25 mA.
- Keep the ESP32-C3 USB-powered during the initial passive-divider test unless the board's external power path has been verified.
- Do not connect USB and external power to the board simultaneously unless the board explicitly supports it.
- The calculated ADC node is 2.50 V. This is near the upper end of the ESP32-C3 ADC's measurable range at high attenuation. Confirm the exact chip/board specifications and selected attenuation before connecting GPIO0. ADC measurement range and absolute-maximum pin voltage are different specifications.
- Do not connect 5 V directly to an ESP32-C3 GPIO.
- Verify the divider node with a working meter before connecting it to the ADC. If the input may exceed 5 V, or if there is no adequate ADC headroom, redesign the divider with a larger attenuation ratio.
- The supply current limit does not make an excessive ADC voltage safe.

## Expected results

| Quantity | Theoretical result |
|---|---:|
| Input | 5.00 V |
| Total resistance | 20 kΩ |
| Divider current | 0.25 mA |
| R1 voltage drop | 2.50 V |
| R2 voltage drop | 2.50 V |
| Divider output | 2.50 V |
| Power per resistor | 0.625 mW |
| Capacitor | 100 nF |
| Time constant | 0.50 ms |
| Cutoff frequency | 318.3 Hz |

## Test procedure and data to record

1. Build the divider with the supply output disabled.
2. Check resistor placement and capacitor connection.
3. Set the supply to 5.0 V with a 10 mA current limit for the divider-only test.
4. Enable the supply and measure the input and divider midpoint with a meter.
5. Confirm the ADC input is within the board's documented range before connecting it.
6. Record supply voltage, actual divider-node voltage, raw ADC values, ADC millivolts, sample count, mean, median, minimum, maximum, and range.
7. Repeat with and without C1 while keeping wiring, sample count, and timing consistent.

No measured results are recorded yet. Add raw readings and photographs after the physical test.

## Conclusion

The equal 10 kΩ divider theoretically converts 5.0 V to 2.50 V and draws 0.25 mA. The 100 nF capacitor forms an approximate 318 Hz low-pass filter at the midpoint. The circuit is a learning prototype; ADC range verification and measured testing are required before treating it as a validated 5 V monitoring input.
