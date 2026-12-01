<img src="doc/subbrand-stm32.svg" width="50" alt="STM32 Subbrand Logo"/>

# __Example: *hal_spi_accelerometer_com_polling*__

**Example version:** 2.0.0

[![User Manual](doc/read_the-UM.svg)](https://dev.st.com/stm32cube-docs/examples/arch-v1/en/index.html "An offline version is also available in the STM32Cube firmware package.")

How to communicate with an external LSM6DSL SPI accelerometer in full-duplex polling mode using the HAL2 API.


## __1. Detailed scenario__

__Initialization phase__: At main program start, the `mx_system_init()` function is called. It initializes the peripherals, nonvolatile memory (such as flash memory, NVM, or external memories), MPU regions (if applicable), the system clock, and the SysTick.

The application executes the following __example steps__:

__Step 1__: Initialize the SPI controller and check the connected accelerometer device by reading the device identification register.

__Step 2__: Configure the accelerometer output data rate.

__Step 3__: Send a read-status command to retrieve the accelerometer status.

__Step 4__: Read the raw X, Y, and Z acceleration values, convert them to milli-g (`mg`), and return to Step 3 to continue polling.

__End of example__: the polling loop stops when an SPI transfer fails. The `ExecStatus` variable records the application status.

> **Note:** `mg` means milli-g, a unit of acceleration (not milligrams of mass): 1 mg = 0.001 g, where `g` is standard gravity (9.80665 m/s^2; therefore, 1 mg is about 0.00981 m/s^2).

If you enable **`USE_TRACE`**, the nominal initialization and polling messages are:

```text
[INFO] Step 1: SPI and accelerometer initialization COMPLETED.
[INFO] Step 2: Accelerometer output data rate configured.
[INFO] Step 3: Accelerometer status read COMPLETED.
[INFO] Step 4: Accelerometer X/Y/Z data read and converted.
```


## __2. Example configuration__

[![Configuration Manual](doc/configure_with-ConfigurationMa.svg)](https://dev.st.com/stm32cube-docs/examples/arch-v1/en/configure/config_toc.html "An offline version is also available in the STM32Cube firmware package.")

__SPI__:

- The SPI instance operates as a controller in full-duplex, two-line mode.

- The clock polarity is HIGH and the clock phase is the second edge, as required by the accelerometer protocol.

- The SPI controller manages chip select on the NSS line.


## __3. Hardware environment and setup__

### __3.1. Generic Setup__

- Plug an Arduino Click SHIELD into the Arduino connector and then attach the LSM6DSL Click board on top of the shield.

<!--
@startuml
@startditaa{doc/example_hal_spi_accelerometer_com_polling-setup.png}
  /-------------------------\                     /--------------------------\
  |          /--------------+                     +--------------\           |
  |          |SPI           |                     |      LSM6DSL  |           |
  |          |              |                     |              |           |
  |          |          SCK *--------+->----------* SCK          |           |
  |          |              |                     |              |           |
  |          |              |                     |              |           |
  |          |         MOSI *--------+->----------* MOSI         |           |
  |          |              |                     |              |           |
  |          |              |                     |              |           |
  |          |         MISO *----------<----------* MISO         |           |
  |          |              |                     |              |           |
  |          |          NSS *--------+->----------* NSS          |           |
  |          |              |                     |              |           |
  |          \--------------+                     +--------------/           |
  |                         |                     |                          |
  |                     GND *---------------------* GND                      |
  |                         |                     |                          |
  |  /------------------\   |                     |  /---------------------\ |
  |  | STM32 Controller |   |                     |  | 3-axis digital      | |
  |  |                  |   |                     |  | accelerometer       | |
  |  |        MCU       |   |                     |  |                     | |
  |  \------------------/   |                     |  \---------------------/ |
  \-------------------------/                     \--------------------------/
@endditaa
@enduml
-->

![example_hal_spi_accelerometer_com_polling-setup](doc/example_hal_spi_accelerometer_com_polling-setup.png)

### __3.2. Specific board setups__

This section describes the exact hardware configurations of your project.

<details>
  <summary>On STM32C5 series.</summary>
  <details>
    <summary>On board NUCLEO-C542RC.</summary>

  |  MCU pin  |  Signal name  |  User Label  |
  |:---------:|:-------------:|:------------:|
  |    PH0    |  RCC_OSC_IN   |      -       |
  |    PH1    |  RCC_OSC_OUT  |      -       |
  |    PA2    |   USART2_TX   |      -       |
  |    PA4    |   SPI1_NSS    |      -       |
  |    PA7    |   SPI1_MOSI   |      -       |
  |    PA6    |   SPI1_MISO   |      -       |
  |    PA5    |   SPI1_SCK    |      -       |

  </details>

  <details>
    <summary>On board NUCLEO-C562RE.</summary>

  |  MCU pin  |  Signal name  |  User Label  |
  |:---------:|:-------------:|:------------:|
  |    PH0    |  RCC_OSC_IN   |      -       |
  |    PH1    |  RCC_OSC_OUT  |      -       |
  |    PA2    |   USART2_TX   |      -       |
  |    PA4    |   SPI1_NSS    |      -       |
  |    PA7    |   SPI1_MOSI   |      -       |
  |    PA6    |   SPI1_MISO   |      -       |
  |    PA5    |   SPI1_SCK    |      -       |

  </details>

  <details>
    <summary>On board NUCLEO-C5A3ZG.</summary>

  |  MCU pin  |  Signal name  |  User Label  |
  |:---------:|:-------------:|:------------:|
  |    PH0    |  RCC_OSC_IN   |      -       |
  |    PH1    |  RCC_OSC_OUT  |      -       |
  |    PA2    |   USART2_TX   |      -       |
  |    PA4    |   SPI1_NSS    |      -       |
  |    PA7    |   SPI1_MOSI   |      -       |
  |    PA6    |   SPI1_MISO   |      -       |
  |    PA5    |   SPI1_SCK    |      -       |

  </details>
</details>



## __4. Troubleshooting__

![Troubleshooting](doc/debug_with-Troubleshooting.svg)

- If initialization fails, check the LSM6DSL Click board's power, ground, and chip-select connection.

- If `AccelDevId` does not match the LSM6DSL device ID (`0x6A`), verify the sensor wiring and confirm that the LSM6DSL Click board is connected.

- If the status register never reports new data, verify the SPI clock mode, sensor wiring, and output data-rate configuration.


## __5. See Also__

[![SeeAlso](doc/go_further_with-STM32.svg)](https://dev.st.com/stm32cube-docs/examples/arch-v1/en/more/more_toc.html "An offline version is also available in the STM32Cube firmware package.")

- `hal_spi_adc_com_polling`: HAL2 full-duplex SPI polling structure.
- `hal_spi_eeprom_com_polling`: HAL2 SPI memory communication example.

More information about the STM32Cube Drivers can be found in the drivers' user manual of the STM32 series you are using.


## __6. License__

Copyright (c) 2026 STMicroelectronics.

This software is licensed under terms that can be found in the LICENSE file in the root directory of this software component.
If no LICENSE file comes with this software, it is provided AS-IS.
