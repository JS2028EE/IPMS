# Experiment 03 — ADC Stability With and Without a 104 Ceramic Capacitor

**Status:** Preliminary A/B test completed.

## Objective

Determine whether a small capacitor from the ADC midpoint to ground reduces short-term variation in ESP32-C3 ADC readings.

## Why it matters to IPMS

Battery voltage monitoring depends on repeatable ADC readings. Filtering can reduce fast disturbances at the measurement node, but it cannot correct a bad connection, wrong pin, missing ground, or incorrect divider ratio.

## Circuit used

The ESP32-C3 was powered through USB-C. Its 3V3 output powered two equal 10 kΩ resistors:

```text
ESP32 3V3
    |
  10 kΩ
    |
    +---------- GPIO0 (ADC)
    |
  10 kΩ
    |
   GND

Capacitor condition:
100 nF from GPIO0 to GND, in parallel with lower 10 kΩ resistor.
```

## Capacitor identification

The ceramic capacitor was marked `104`.

[
10	imes10^4pF=100,000pF=100nF=0.1mu F
]

Therefore it is **100 nF**, not 100 pF.

## Theoretical calculation

For equal resistors:

[
V_{GPIO0}=3.3Vrac{10kOmega}{10kOmega+10kOmega}=1.65V
]

Divider current:

[
I=rac{3.3V}{20kOmega}=0.165mA
]

Thevenin resistance at the divider midpoint:

[
R_{th}=10kOmegaparallel10kOmega=5kOmega
]

Approximate RC time constant:

[
	au=R_{th}C=(5kOmega)(100nF)=0.5ms
]

Approximate cutoff frequency:

[
f_c=rac{1}{2pi R_{th}C}approx318Hz
]

This is a first-order approximation. The ADC input circuit, board layout, breadboard parasitics, and capacitor tolerance can influence the real response.

## Raw data — capacitor connected

15 samples:

| # | Raw ADC | Reported voltage (mV) |
|---:|---:|---:|
| 1 | 2218 | 1662 |
| 2 | 2219 | 1664 |
| 3 | 2218 | 1664 |
| 4 | 2219 | 1664 |
| 5 | 2219 | 1664 |
| 6 | 2222 | 1664 |
| 7 | 2218 | 1664 |
| 8 | 2219 | 1664 |
| 9 | 2220 | 1664 |
| 10 | 2220 | 1664 |
| 11 | 2220 | 1662 |
| 12 | 2219 | 1664 |
| 13 | 2219 | 1661 |
| 14 | 2218 | 1664 |
| 15 | 2220 | 1662 |

Calculated statistics:
- Sample count: 15.
- Mean raw ADC: 2219.2.
- Raw minimum: 2218.
- Raw maximum: 2222.
- Raw range: 4 counts.
- Mean reported voltage: 1663.4 mV.
- Voltage minimum: 1661 mV.
- Voltage maximum: 1664 mV.
- Voltage range: 3 mV.

## Raw data — capacitor disconnected

18 samples:

| # | Raw ADC | Reported voltage (mV) |
|---:|---:|---:|
| 1 | 2223 | 1664 |
| 2 | 2221 | 1673 |
| 3 | 2220 | 1686 |
| 4 | 2232 | 1672 |
| 5 | 2219 | 1661 |
| 6 | 2220 | 1672 |
| 7 | 2219 | 1641 |
| 8 | 2219 | 1665 |
| 9 | 2221 | 1665 |
| 10 | 2221 | 1651 |
| 11 | 2207 | 1664 |
| 12 | 2216 | 1664 |
| 13 | 2216 | 1660 |
| 14 | 2220 | 1661 |
| 15 | 2217 | 1651 |
| 16 | 2217 | 1664 |
| 17 | 2232 | 1660 |
| 18 | 2220 | 1664 |

Calculated statistics:
- Sample count: 18.
- Mean raw ADC: 2220.0.
- Raw minimum: 2207.
- Raw maximum: 2232.
- Raw range: 25 counts.
- Mean reported voltage: approximately 1663.2 mV.
- Voltage minimum: 1641 mV.
- Voltage maximum: 1686 mV.
- Voltage range: 45 mV.

## Comparison

| Metric | With 100 nF | Without capacitor |
|---|---:|---:|
| Samples | 15 | 18 |
| Mean raw ADC | 2219.2 | 2220.0 |
| Raw range | 4 counts | 25 counts |
| Mean reported voltage | 1663.4 mV | 1663.2 mV |
| Reported voltage range | 3 mV | 45 mV |

The reported voltage range was reduced by:

[
rac{45-3}{45}	imes100%=93.3%
]

This 93.3% figure describes the reduction in the observed min-to-max range for these two sample sets only. It is not a general noise-reduction guarantee or a calibrated accuracy result.

## Theory versus measurement

- Theoretical divider midpoint: 1.650 V.
- Mean reported voltage with capacitor: 1.6634 V.
- Difference: 13.4 mV (approximately 0.81% relative to 1.650 V).

The board's 3V3 rail was not independently measured with a calibrated instrument, so this difference cannot be attributed solely to ADC error.

## Conclusion

In the reported test, the 100 nF capacitor condition produced a substantially narrower reading range. This is consistent with the capacitor acting as a low-pass filter at the ADC node. The near-identical mean values are consistent with filtering affecting fast variation more than the DC divider ratio.

The result is preliminary because the two sample sets had different sample counts and were recorded sequentially. More controlled repeated A/B trials are required.

## Limitations

- No calibrated multimeter/reference measurement.
- Sample counts differ between conditions.
- Test order was sequential.
- Breadboard contact quality and jumper layout were not independently verified.
- ADC accuracy and calibration remain unknown.
- The result does not prove that the capacitor repaired a floating pin or a poor contact; the tested divider was connected to a defined 3V3/GND source.

## Next step

Repeat the A/B test at identical source voltage, sample count, sample timing, wiring layout, and test duration. Alternate the capacitor condition and calculate mean, range, and standard deviation for multiple runs.
