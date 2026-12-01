<img src="doc/subbrand-stm32.svg" width="50" alt="STM32 Subbrand Logo"/>

# __Example: *ll_i2s_transmit_com_dma_controller*__*__

**Example version:** 2.0.8

[![User Manual](doc/read_the-UM.svg)](https://dev.st.com/stm32cube-docs/examples/arch-v1/en/index.html "An offline version is also available in the STM32Cube firmware package.")

How to manage an I2S transmission in DMA modeas controller using the LL APIs.


## __1. Detailed scenario__

This example consists on transmitting a buffer in DMA mode to an oscilloscope.

The transmitted buffer comes from an extract of an audio sample (artofgardens-instr by Dan O'Connor) that has been encoded with the standard PCM Short with a data length 16bits and a frequency of 96kHz.

__Initialization phase__: At main program start, the `mx_system_init()` function is called. It initializes the peripherals, nonvolatile memory (such as flash memory, NVM, or external memories), MPU regions (if applicable), the system clock, and the SysTick.

The application executes the following __example steps__:

__Step 1__: Initializes the I2S instance.

__Step 2__: Initiates the transmission of the audio sample data buffer in DMA mode.

__Step 3__: Waits for one of these I2S interrupts: transfer complete or transfer error.

On most boards, the LED shares its pin with the I2S CK. Therefore, this example does not have a status LED.

__End of example__:
Checks that there is activities on the I2S lines in the oscilloscope interface. If a logic analyzer is used and can decode I2S lines (I2S_CK, I2S_SDO and I2S_WS), the data decoded should be the same as in the buffer sent.

You can verify that the example runs properly via the `ExecStatus` variable.


## __2. Example configuration__

[![Configuration Manual](doc/configure_with-ConfigurationMa.svg)](https://dev.st.com/stm32cube-docs/examples/arch-v1/en/configure/config_toc.html "An offline version is also available in the STM32Cube firmware package.")

__I2S__:

The example uses I2S transmission on the lines clock signal, word select and serial data. It sends data, in DMA mode.
For this purpose, the I2S instance of the controller board should be configured as Master transmitter mode.
The I2S is also configured to use the standard PCM short, 16bits data length and a frequency of 96kHz.


## __3. Hardware environment and setup__

### __3.1. Generic Setup__

This section describes the hardware setup principles that apply to any board.

<!--
@startuml
@startditaa{doc/ASCII_i2s_one_board.png}
    +-------------------------+                     +-------------------------+
    |          +--------------+                     +--------------+          |
    |          |STM32 I2Si    |                     |Logic Analyzer|          |
    |          |              |                     |              |          |
    |          |      I2Si_CK *------------------+->*              |          |
    |          |              |                     |              |          |
    |          |     I2Si_SDO *------------------+->*              |          |
    |          |              |                     |              |          |
    |          |     I2Si_WS  *------------------+->*              |          |
    |          |              |                     |              |          |
    |          |              |                     |              |          |
    |          |              |                     |              |          |
    |          +--------------+                     +--------------+          |
    |                         |                     |                         |
    |                     GND *---------------------* GND                     |
    |                         |                     |                         |
    | STM32 Controller MCU    |                     |            Oscilloscope |
    +-------------------------+                     +-------------------------+
@endditaa
@enduml
-->

![hardware setup](doc/ASCII_i2s_one_board.png)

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
  |    PA7    |   I2S1_SDO    |      -       |
  |   PA15    |    I2S1_WS    |      -       |
  |    PA5    |    I2S1_CK    |      -       |

  </details>

  <details>
    <summary>On board NUCLEO-C562RE.</summary>

  |  MCU pin  |  Signal name  |  User Label  |
  |:---------:|:-------------:|:------------:|
  |    PH0    |  RCC_OSC_IN   |      -       |
  |    PH1    |  RCC_OSC_OUT  |      -       |
  |    PA7    |   I2S1_SDO    |      -       |
  |   PA15    |    I2S1_WS    |      -       |
  |    PA5    |    I2S1_CK    |      -       |

  </details>

  <details>
    <summary>On board NUCLEO-C5A3ZG.</summary>

  |  MCU pin  |  Signal name  |  User Label  |
  |:---------:|:-------------:|:------------:|
  |    PH0    |  RCC_OSC_IN   |      -       |
  |    PH1    |  RCC_OSC_OUT  |      -       |
  |    PA7    |   I2S1_SDO    |      -       |
  |   PA15    |    I2S1_WS    |      -       |
  |    PA5    |    I2S1_CK    |      -       |

  </details>

  <details>
    <summary>On board NUCLEO-C5K1RC.</summary>

  |  MCU pin  |  Signal name  |  User Label  |
  |:---------:|:-------------:|:------------:|
  |    PH0    |  RCC_OSC_IN   |      -       |
  |    PH1    |  RCC_OSC_OUT  |      -       |
  |    PA7    |   I2S1_SDO    |      -       |
  |   PA15    |    I2S1_WS    |      -       |
  |    PA5    |    I2S1_CK    |      -       |

  </details>

  <details>
    <summary>On board NUCLEO-C5Q1ZG.</summary>

  |  MCU pin  |  Signal name  |  User Label  |
  |:---------:|:-------------:|:------------:|
  |    PH0    |  RCC_OSC_IN   |      -       |
  |    PH1    |  RCC_OSC_OUT  |      -       |
  |    PA7    |   I2S1_SDO    |      -       |
  |   PA15    |    I2S1_WS    |      -       |
  |    PA5    |    I2S1_CK    |      -       |

  </details>
</details>






## __4. Troubleshooting__

[![Troubleshooting](doc/debug_with-Troubleshooting.svg)](https://dev.st.com/stm32cube-docs/examples/arch-v1/en/debug/debug_toc.html "An offline version is also available in the STM32Cube firmware package.")

Find below the points of attention for this specific example.

__Tool configuration__: When using the logic analyzer to check the transmitted data, the configuration should be the same as the one of I2S: standard PCM short for 16 bits data length and a frequency of 96kHz.

__LED twinkling__: Most boards have a LED connected to the same pin as I2S SCK from arduino connector. This LED can twinkle during I2S transmission.

__Error handling__: In LL examples, error handling is controlled by the USE_LL_APP_ERROR constant in the application files to reduce code footprint. This compilation flag is disabled by default. If the example does not behave as expected, enable error handling for debugging by setting USE_LL_APP_ERROR to 1 in ll_example.h.


## __5. See Also__

[![SeeAlso](doc/go_further_with-STM32.svg)](https://dev.st.com/stm32cube-docs/examples/arch-v1/en/more/more_toc.html "An offline version is also available in the Cube Firmware package.")

The documentation of the drivers of the relevant STM32 series contains more detailed information.

More information about the STM32 ecosystem can be found in the [STM32 MCU Developer Zone](https://www.st.com/content/st_com/en/stm32-mcu-developer-zone/embedded-software.html).


## __6. License__

Copyright (c) 2025 STMicroelectronics.

This software is licensed under terms that can be found in the LICENSE file in the root directory
of this software component.
If no LICENSE file comes with this software, it is provided AS-IS.
