# Hardware test plan

Use an unmodified NUCLEO-F446RE with the onboard ST-LINK and a USB Mini-B data cable. Start from a fresh STM32CubeIDE empty C project at the 16 MHz reset clock. Capture the IDE and compiler versions with the first working commit.

Use only the board's own output. Disconnect USB before changing wiring. Keep PA0 between board ground and the analog reference, nominally 3.3 V. Do not apply 5 V, negative voltages, mains or an external source. No isolation or input protection is provided.

### 01 · Establish a serial console

Leave the headers disconnected. Enable GPIOA, configure PA5 as an output and toggle LD2. Configure PA2 and PA3 for USART2, AF7. Use the ST-LINK virtual COM port at 115200 baud, 8N1. Capture a few lines of readable output. Explain the difference between changing a mode bit and writing an output bit.

### 02 · Check DC conversion

Connect A2 (PA4) through 1 kΩ to A0 (PA0). Test the three codes in [dc.csv](../measurements/dc.csv). Record the ADC count, the reference voltage used and a multimeter reading if available. Leave unmeasured cells empty. Use a separate row for each trial.

### 03 · Verify the generator

Use a 64-entry table with TIM6 and circular DMA. Calculate the requested output frequency from the timer clock, prescaler, reload and table length. Compare predicted extrema with the ADC readings. Label any independent instrument used.

### 04 · Check the oscilloscope

Use TIM2 to trigger ADC1 and DMA2 to capture a finite record. Start at a 1 kHz sine setting and 100 kS/s. Confirm 2,048 samples, estimate samples per period and export the raw record. Record both measured frequency and the requested setting. A demo trace belongs in a clearly labelled simulation section.

### 05 · Measure the filter

Use six 1 kΩ resistors in series between A2 and A0. Measure the baseline at each frequency. With USB disconnected, add 100 nF from A0 to board GND. Repeat the sweep and save the ten 100 kS/s CSV files in measurements/raw with names base-100.csv, filter-100.csv and likewise for 250, 500, 1000 and 2000 Hz. Run `python tools/filter_report.py --revision HASH` with the tested code hash or complete [filter.csv](../measurements/filter.csv) by hand. Gain equals filtered Vpp divided by baseline Vpp at the same frequency. The nominal cutoff is about 265 Hz. Record deviations and plausible causes.

### Evidence conventions

Use descriptive paths such as `media/uart-terminal.png` and `measurements/loopback-1khz-100ksps.csv`. Keep raw exports unedited. Add the tested firmware commit hash to the subsequent log entry or measurement sheet. A board measurement and an ideal simulation must be labelled separately.

### 06 · Local controls

Tag the working PC build and branch for the display. Photograph the module markings, check supply and interface selection, then record three clean colour-bar resets. Check all five frequency presets and all three waveform shapes. Test 10 detents in each direction, then ten presses. HOLD must freeze the trace without changing settings when the knob is turned. Keep a short video and the firmware hash.

### 07 · Perfboard

Compare 25 continuity checks to the net list. Record the open-shunt baseline and the filtered result for the same 1 kHz sine. Compare with the earlier breadboard recording. Remove the breadboard loopback before connecting the carrier. Change wiring only with USB unplugged.

### 08 · Carrier and enclosure

Check the actual parts against the print. Save ERC, DRC and Gerber review evidence. Repeat the unpowered tests and subsystem bring-up from the perfboard. Record five cold starts and 15 minutes of operation after final assembly. Keep screenshots, raw files, CAD revision, failed tests and repair notes. Label the code for PC exports separately from the local firmware.
