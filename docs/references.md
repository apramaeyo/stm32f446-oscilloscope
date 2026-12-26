# References and implementation notes

## Hardware documentation

- [ST UM1724](https://www.st.com/resource/en/user_manual/dm00105823-stm32-nucleo64-boards-mb1136-stmicroelectronics.pdf) — CN8 pin mapping and ST-LINK serial routing.
- [ST RM0390](https://www.st.com/resource/en/reference_manual/dm00135183.pdf) — RCC, GPIO, USART, timers, DMA request mapping, ADC and DAC register fields.
- [STM32F446RE datasheet](https://www.st.com/resource/en/datasheet/stm32f446re.pdf) — electrical limits and analog characteristics.

## Learning references

- [ControllersTech DAC tutorial](https://controllerstech.com/dac-in-stm32/)
- [ControllersTech timer-triggered ADC tutorial](https://controllerstech.com/stm32-adc-part-7-external-trigger-source-selection/)
- [F446RE oscilloscope with a PC viewer](https://github.com/mandarsewalkar/STM32_Digital_Oscilloscope)

## Origin of the work

The initial documentation templates, lab plan and the filter analysis tool and a separate reference implementation were prepared with ChatGPT. The initial repository contains the plan, recording sheets and analysis tool. Implementation decisions, code adaptations and hardware results will be documented in the [build log](build-log.md).

<!-- Keep this note accurate as the project evolves. Identify code you wrote, code you adapted, generated startup files, and reused viewer code. Preserve any required license notices. -->
