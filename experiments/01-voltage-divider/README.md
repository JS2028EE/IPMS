# Experiment 01 — Basic Resistor Voltage Divider

**Status:** Theory and calculations completed.

## Objective

Understand how two resistors divide an input voltage and calculate the midpoint voltage, current, and resistor power.

## Relevance to IPMS

A voltage divider can scale a power-source voltage to a lower level for measurement. The divider is a foundational circuit for the planned battery-monitoring subsystem.

## Circuit

```text
       Vin = 5 V
          |
       R1 = 10 kΩ
          |
          +------ Vout
          |
       R2 = 10 kΩ
          |
         GND
```

## Given values

- Input voltage: 5.0 V
- R1: 10 kΩ
- R2: 10 kΩ

## Equations

[
V_{out}=V_{in}rac{R_2}{R_1+R_2}
]

[
I=rac{V_{in}}{R_1+R_2}
]

[
V=IR
qquad
P=VI=I^2R
]

## Calculations

Total resistance:

[
R_T=10kOmega+10kOmega=20kOmega
]

Divider current:

[
I=rac{5V}{20,000Omega}=0.00025A=0.25mA
]

Voltage across each equal resistor:

[
V_R=(0.00025A)(10,000Omega)=2.5V
]

Output:

[
oxed{V_{out}=2.5V}
]

Power per resistor:

[
P=I^2R=(0.00025)^2(10,000)=0.000625W=0.625mW
]

Total divider power:

[
P_T=1.25mW
]

## Result

The theoretical midpoint is 2.5 V. The current is 0.25 mA. Each resistor dissipates 0.625 mW.

## Limitations

- The formula assumes the divider output is effectively unloaded.
- Resistor tolerance changes the actual ratio.
- A divider is not a voltage regulator.
- A divider connected to an ADC must be designed for the maximum possible source voltage and the exact ADC input limits.
- Never connect 5 V directly to an ESP32-C3 GPIO.

## Follow-up

Experiment 01B examines a 3-resistor divider proposal for scaling a 5 V source to approximately 1.667 V at the ADC node.
