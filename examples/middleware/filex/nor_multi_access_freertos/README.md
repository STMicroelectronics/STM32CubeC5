<img src="doc/subbrand-stm32.svg" width="50" alt="STM32 Subbrand Logo"/>

# __Example: *filex_nor_multi_access_freertos*__

**Example version:** 2.0.5

[![User Manual](doc/read_the-UM.svg)](https://dev.st.com/stm32cube-docs/examples/arch-v1/en/index.html "An offline version is also available in the STM32Cube firmware package.")

This application provides an example of FileX stack usage.

It demonstrates the FileX's concurrent file access capabilities. The application is designed to execute file operations on the NOR flash device. The code provides all required software code for handling NOR flash I/O operations.

The application starts by initializing the FileX system and creating threads to handle concurrent file operations. At this stage, all FileX resources are created, the NOR flash driver is initialized, and the application creates 3 threads with the same priorities:

- main_task used to initialize the NOR flash driver and opening it as a FileX Media.
- fx_thread_one used to create, write, and read operations for file fx_file_one.
- fx_thread_two used to create, write, and read operations for file fx_file_two.


## __1. Detailed scenario__

__Initialization phase__: At main program start, the `mx_system_init()` function is called. It initializes the peripherals, nonvolatile memory (such as NOR flash memory), MPU regions (if applicable), the system clock, and the SysTick.

The application executes the following __example steps__:

- __Step 1__: Creates an event and 3 tasks with the same priority.
- __Step 2__: Starts the FreeRTOS scheduler.
- __Step 3__: Use 'task entry' to initialize the NOR flash driver and open it as a FileX Media.
- __Step 4__: Use 'task one' to perform create, write, and read operations on the file fx_file_one.
- __Step 5__: Use 'task two' to execute creation, writing, and reading operations for the file fx_file_two.
- __Step 6__: Complete the scenario by ensuring that the media is properly closed.


__End of example__: After Step 6, the example is completed. You can check its status via the status LED.


## __2. Example configuration__

[![Configuration Manual](doc/configure_with-ConfigurationMa.svg)](https://dev.st.com/stm32cube-docs/examples/arch-v1/en/configure/config_toc.html "An offline version is also available in the STM32Cube firmware package.")

- *NOR*: is configured with the following features and settings:
- Write and erase operations enabled
- Optimized for concurrent access
- Configured for high-speed operations
- Selected GPIO pins support the NOR alternate function. They are configured in push-pull mode with no pull-up or pull-down.


## __3. Hardware environment and setup__

### __3.1. Generic Setup__

This section describes the hardware setup principles that apply to any board.

```text
  +-------------------------+                     +-------------------------+
  |          +--------------+                     |                         |
  |          | STM32 SPIi   |                     |                         |
  |          |              |                     |                         |
  |          |         SCLK *---------------------* SCLK                    |
  |          |              |                     |                         |
  |          |         MOSI *---------------------* MOSI                    |
  |          |              |                     |                         |
  |          |         MISO *---------------------* MISO                    |
  |          |              |                     |                         |
  |          |           CS *---------------------* CS#                     |
  |          |              |                     |                         |
  |          |              |                     |                         |
  |          +--------------+                     |                         |
  |                         |                     |                         |
  | STM32 MCU               |                     |       W25Q128J          |
  +-------------------------+                     +-------------------------+
```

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
  |    PA7    |   SPI1_MOSI   |      -       |
  |    PA6    |   SPI1_MISO   |      -       |
  |    PA5    |   SPI1_SCK    |      -       |
  |    PC6    |     GPIO      |      -       |
  |   PC13    |     GPIO      |      -       |

  On the NUCLEO-C542RC board, the external W25Q128J memory is connected via the SPI interface. The W25Q128J NOR Flash memory supports up to 133 MHz, except for Read Data operation, which supports up to 50 MHz. In this example, SPI1 uses PCLK2 at 144 MHz with a prescaler of 16, resulting in a 9 MHz SPI clock.

  </details>

  <details>
    <summary>On board NUCLEO-C562RE.</summary>

  |  MCU pin  |  Signal name  |  User Label  |
  |:---------:|:-------------:|:------------:|
  |    PH0    |  RCC_OSC_IN   |      -       |
  |    PH1    |  RCC_OSC_OUT  |      -       |
  |    PA2    |   USART2_TX   |      -       |
  |    PA7    |   SPI1_MOSI   |      -       |
  |    PA6    |   SPI1_MISO   |      -       |
  |    PA5    |   SPI1_SCK    |      -       |
  |    PC6    |     GPIO      |      -       |
  |   PC13    |     GPIO      |      -       |

  On the NUCLEO-C562RE board, the external W25Q128J memory is connected via the SPI interface.The W25Q128J NOR Flash memory supports up to 133 MHz except for Read Data operation, which supports up to 50 MHz. For this example, the SPI1 clock is set to 2 MHz.

  </details>

  <details>
    <summary>On board NUCLEO-C5K1RC.</summary>

  |  MCU pin  |  Signal name  |  User Label  |
  |:---------:|:-------------:|:------------:|
  |    PH0    |  RCC_OSC_IN   |      -       |
  |    PH1    |  RCC_OSC_OUT  |      -       |
  |    PA2    |   USART2_TX   |      -       |
  |    PA7    |   SPI1_MOSI   |      -       |
  |    PA6    |   SPI1_MISO   |      -       |
  |    PA5    |   SPI1_SCK    |      -       |
  |    PA8    |     GPIO      |      -       |
  |   PC13    |     GPIO      |      -       |

  On the NUCLEO-C5K1RC board, the external W25Q128J memory is connected via SPI1 on Arduino D13/D12/D11, with chip select on Arduino D10. The W25Q128J NOR Flash memory supports up to 133 MHz except for Read Data operation, which supports up to 50 MHz. For this example, the SPI1 clock is set to 2 MHz.

  </details>

  <details>
    <summary>On board NUCLEO-C5Q1ZG.</summary>

  |  MCU pin  |  Signal name  |  User Label  |
  |:---------:|:-------------:|:------------:|
  |    PH0    |  RCC_OSC_IN   |      -       |
  |    PH1    |  RCC_OSC_OUT  |      -       |
  |    PA2    |   USART2_TX   |      -       |
  |    PA7    |   SPI1_MOSI   |      -       |
  |    PA6    |   SPI1_MISO   |      -       |
  |    PA5    |   SPI1_SCK    |      -       |
  |    PA8    |     GPIO      |      -       |
  |   PC13    |     GPIO      |      -       |

  On the NUCLEO-C5Q1ZG board, the external W25Q128J memory is connected via SPI1 on Arduino D13/D12/D11, with chip select on Arduino D10. The W25Q128J NOR Flash memory supports up to 133 MHz except for Read Data operation, which supports up to 50 MHz. For this example, the SPI1 clock is set to 2 MHz.

  </details>
</details>






## __4. Troubleshooting__

[![Troubleshooting](doc/debug_with-Troubleshooting.svg)](https://dev.st.com/stm32cube-docs/examples/arch-v1/en/debug/debug_toc.html "An offline version is also available in the STM32Cube firmware package.")


## __5. See Also__

[![SeeAlso](doc/go_further_with-STM32.svg)](https://dev.st.com/stm32cube-docs/examples/arch-v1/en/more/more_toc.html "An offline version is also available in the STM32Cube firmware package.")


## __6. License__

Copyright (c) 2026 STMicroelectronics.

This software is licensed under terms that can be found in the LICENSE file in the root directory
of this software component.
If no LICENSE file comes with this software, it is provided AS - IS.
