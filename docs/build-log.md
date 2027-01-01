# Build log

## 00 · Design plan

**Question.** Can I generate a waveform and capture it on the same STM32 while keeping generation and sampling independent?

**Approach.** Use separate hardware timers for the DAC and ADC. First check serial communication so I can observe raw ADC counts before writing a viewer.

**Open issue.** The DAC and ADC share a clock and reference. Loopback can catch wiring and firmware errors, but an independent instrument is needed to check absolute frequency or voltage.

**Next test.** Toggle PA5 and transmit a repeating line on USART2. See the [test plan](test-plan.md).

<!-- Copy the following block ABOVE the previous entry for each actual session.
Remove these surrounding comment markers from your new entry.

## YYYY-MM-DD · 01 · GPIO and UART

**Goal.** What question did I test?

**What I wrote.** Name a function, register field or circuit change. Credit any adaptation.

**Prediction.** State one expected value or behaviour before running the test.

**Observed.** Record measured values with units, settings and repeat count, or describe exactly what failed.

**Debugging.** What did I check? What evidence ruled a cause in or out?

**Evidence.** Link a screenshot, CSV, photo or waveform with a relative path.

**Next.** State the next experiment.

-->

## Lesson 01 – GPIO and LED Blinking

Date: 2026-12-27
Firmware commit: 9627c49
Status: Completed

### Objective
Control the onboard LED using register-level programming.

### Concepts learned
- Memory-mapped registers
- Volatile pointers
- Bitwise operations
- GPIO clock configuration

### Testing
- Board: NUCLEO-F446RE
- Pin: PA5
- Result: LED blinks successfully.

### Problems encountered
- Incorrect bit masking.
- Learned how to calculate masks using bit shifting.

### Next step
Implement USART2 communication.

## Lesson 02 – USART2 Communication

Date: 2026-12-28

### Objective
Transmit text from the STM32F446RE to a PC using
register-level USART2 programming.

### Hardware configuration
- MCU – STM32F446RE
- TX – PA2
- RX – PA3
- Alternate function – AF7
- Baud rate – 115200
- Interface – ST-LINK Virtual COM Port

### Concepts learned
- AHB1 and APB1 peripheral clocks
- GPIO alternate functions
- Baud rate calculation
- UART status and data registers
- Polling-based transmission
- Character pointers and strings

### Testing
- Firmware commit – f0ac98d
- Expected output – F446 ready
- Observed output – F446 ready
- Status – INSERT_STATUS

### Evidence

![USART2 terminal](../media/uart-terminal.png)

### Problems encountered
-

### Next step
Implement ADC and DAC loopback.


## Lesson 03 – ADC and DAC Loopback

Date: 2027-01-01

### Objective

Generate a DC voltage using the internal DAC and
measure it using ADC1.

### Hardware

- STM32 NUCLEO-F446RE
- 1 kΩ series resistor
- DAC output PA4
- ADC input PA0

### Configuration

- 12-bit ADC and DAC
- Software-triggered ADC conversion
- 28-cycle sampling time
- 115200 baud USART2

### Concepts learned

- Analog GPIO configuration
- ADC software triggering
- EOC flag polling
- DAC voltage generation
- Integer-based voltage calculation
- ADC averaging

### Results

[DC measurements](../measurements/dc.csv)

![Breadboard](../media/lab03-breadboard.jpg)

![Serial output](../media/lab03-uart-2048.png)

### Observations

Add measured variation, voltage differences and
any debugging steps here.

### Limitations

ADC and DAC share a voltage reference.
Loopback alone cannot verify absolute accuracy.

### Next milestone

Generate periodic waveforms using TIM6 and DMA.