# NUCLEO-F446RE wiring

Power off before changing connections. These experiments use only the Nucleo's own output, its ground and passive components. The USB-connected circuit has no isolation, input attenuation or overvoltage protection. The analog input must remain inside 0 V to VREF+ (nominally 3.3 V). Do not attach a second source.

| Mode | A2 (PA4 DAC) to A0 (PA0 ADC) | A0 to board GND |
|---|---|---|
| LED and UART | Leave disconnected | Leave disconnected |
| DC and waveform loopback | One 1 kΩ resistor | Open |
| Filter baseline | Six 1 kΩ resistors in series | Open |
| Filter sweep | Keep the same six resistors | 100 nF ceramic |

PA2 and PA3 are the onboard ST-LINK serial connection. A2 is PA4. A0 is PA0. Leave D0 and D1 alone.
