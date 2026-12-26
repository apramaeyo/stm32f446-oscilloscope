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
