# Arduino Core for MAX32655FTHR (Arm Cortex-M4F)

An Arduino hardware core (`maxim:max32655`) for the **Analog Devices / Maxim Integrated MAX32655FTHR** (`FTHR_Apps_P1`) development board, powered by the **MAX32655** Arm Cortex-M4F @ 100 MHz microcontroller (512 KB Flash, 128 KB SRAM) and built on the official Analog Devices MSDK CMSIS and PeriphDrivers.

## Features

- **Core Architecture**: Arm Cortex-M4F (`-mcpu=cortex-m4 -mfpu=fpv4-sp-d16 -mfloat-abi=hard` default, `softfp` selectable)
- **Timing & Delays**: `SysTick` 1 ms `millis()` / `micros()` + `DWT->CYCCNT` sub-microsecond `delayMicroseconds()` and MSDK `MXC_Delay*` compatibility
- **Digital I/O**: `pinMode()` (`INPUT`, `OUTPUT`, `INPUT_PULLUP`, `INPUT_PULLDOWN`, `OUTPUT_OPENDRAIN`), `digitalWrite()`, `digitalRead()`, `digitalToggle()`, `shiftIn()`, `shiftOut()`, `pulseIn()`
- **External Interrupts**: `attachInterrupt()` / `detachInterrupt()` on all Port 0, 1, 2, and Port 3 (`P3.1` wakeup button) pins
- **Analog Input (ADC)**: `analogRead()`, `analogReadResolution(1..16)` (10-bit native Sigma-Delta ADC on `A0`..`A7` / `P2.0`..`P2.7`), `analogReference()`
- **PWM (`analogWrite`)**: Hardware 32-bit timer PWM (`TMR0..TMR3`) on hardware timer pins (`P0.2`, `P0.14`, `P0.20`, `P0.26` / `LED_BLUE`, `P1.6`) + `TMR4`-backed software PWM on all remaining GPIO pins, with `analogWriteResolution()` and `analogWriteFrequency()`
- **Tone**: `tone()` / `noTone()` using `TMR5`
- **Serial (`UartClass`)**: Interrupt-buffered `Serial` (`UART0` / DAPLink VCOM), `Serial1` (`UART1`), `Serial2` (`UART2`), `Serial3` (`UART3` LPUART)
- **I2C (`Wire`)**: `Wire` (`MXC_I2C1` Feather SDA/SCL + MAX20303 PMIC), `Wire1` (`MXC_I2C2`), `Wire2` (`MXC_I2C0`), Master and Slave modes
- **SPI (`SPI`)**: `SPI` (`MXC_SPI1` Feather SPI), `SPI0` (`MXC_SPI0` SD/QSPI bus) with `SPISettings`

## MAX32655FTHR Pin Mapping

| Arduino Pin | MCU Pin | Function / Board Role |
|---|---|---|
| `D0` / `PIN_SERIAL_RX` | `P0.0` | `UART0_RX` (DAPLink Virtual COM) |
| `D1` / `PIN_SERIAL_TX` | `P0.1` | `UART0_TX` (DAPLink Virtual COM) |
| `D2` / `PIN_BUTTON1` / `SW2` | `P0.2` | User Button SW2 / `TMR0` PWM |
| `D3` / `PIN_BUTTON2` / `SW3` | `P0.3` | User Button SW3 |
| `D4` / `PIN_SD_SS` | `P0.4` | MicroSD `SPI0_SS0` |
| `D5..D7` | `P0.5..P0.7` | `SPI0` (`MOSI`, `MISO`, `SCK`) |
| `D12` / `D13` | `P0.12` / `P0.13` | `UART1_RX` / `UART1_TX` (`Serial1`) |
| `D14` | `P0.14` | `TMR1` PWM |
| `D15` / `PIN_SD_PWR` | `P0.15` | MicroSD Power Control |
| `D16` / `SCL` | `P0.16` | `I2C1_SCL` (`Wire`, MAX20303 PMIC, Feather SCL) |
| `D17` / `SDA` | `P0.17` | `I2C1_SDA` (`Wire`, MAX20303 PMIC, Feather SDA) |
| `D18` / `LED_RED` / `LED_BUILTIN` | `P0.18` | Red RGB LED (active-low) |
| `D19` / `LED_GREEN` | `P0.19` | Green RGB LED (active-low) |
| `D20` / `SS` | `P0.20` | `SPI1_SS0` / `TMR1_MapB` PWM |
| `D21..D23` / `MOSI,MISO,SCK` | `P0.21..P0.23` | `SPI1` (`SPI`) |
| `D26` / `LED_BLUE` | `P0.26` | Blue RGB LED (active-low) / `TMR2` PWM |
| `P1_0` / `P1_1` | `P1.0` / `P1.1` | `UART2_RX` / `UART2_TX` (`Serial2`) |
| `P1_6` | `P1.6` | `TMR3` PWM |
| `A0..A5` | `P2.0..P2.5` | ADC `AIN0..AIN5` |
| `A6..A7` | `P2.6..P2.7` | ADC `AIN6..AIN7` / `UART3` (`Serial3`) |
| `PIN_BUTTON3` / `SW4` | `P3.1` | User Wakeup Button SW4 |

## Compiling & Uploading with `arduino-cli`

```powershell
arduino-cli compile --config-file arduino-cli.yaml --fqbn maxim:max32655:max32655fthr examples/BlinkRGB
arduino-cli upload --config-file arduino-cli.yaml --fqbn maxim:max32655:max32655fthr examples/BlinkRGB
```

OpenOCD target configuration is bundled at `hardware/maxim/max32655/tools/openocd/target/max32655.cfg` (configured in `platform.txt` for CMSIS-DAP / DAPLink via `xpack-openocd`).

To use in Arduino IDE, copy or symlink `hardware/maxim` into your Arduino sketchbook's `hardware/` folder (or the `directories.user` path in `~/.arduinoIDE/arduino-cli.yaml`).

## Examples

- `examples/BlinkRGB` — On-board RGB LED (`LED_RED`, `LED_GREEN`, `LED_BLUE`) and button (`PIN_BUTTON1`) demo
- `examples/CoreSelfTest` — Core API smoke-test sketch
- `examples/HardwareVerification` — Full on-target verification suite over `Serial` (115200 baud) testing 100 MHz clock, Cortex-M4F FPU, `millis`/`micros`/`delayMicroseconds`, GPIO, `attachInterrupt`, ADC, hardware/software PWM, `tone`, `Wire` I2C scan (`0x18` MAX9867 + `0x28` MAX20303), `SPI`, `printf`, and heap allocation
