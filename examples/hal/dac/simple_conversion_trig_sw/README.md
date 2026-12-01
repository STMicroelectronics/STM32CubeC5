<img src="doc/subbrand-stm32.svg" width="50" alt="STM32 Subbrand Logo"/>

# __Example: *hal_dac_simple_conversion_trig_sw*__

**Example version:** 2.0.8

[![User Manual](doc/read_the-UM.svg)](https://dev.st.com/stm32cube-docs/examples/arch-v1/en/index.html "An offline version is also available in the Cube firmware package.")

How to use the DAC HAL API to generate signals using the software trigger feature.


## __1. Detailed scenario__

__Initialization phase__: At main program start, the `mx_system_init()` function is called. It initializes the peripherals, nonvolatile memory (such as flash memory, NVM, or external memories), MPU regions (if applicable), the system clock, and the SysTick.

The application executes the following __example steps__:

__Step 1__: `app_init()` Initializes the DAC.

__Step 2__: The DAC outputs a different voltage at each call. The DAC conversion is triggered by using
the software trigger feature.
              The __Step 2__ is executed indefinitely if no error occurs.

__End of example__: The DAC conversion is repeated endlessly (step 2 is running in a loop)
as long as there is no error.\
The example status is reported via the variable **`ExecStatus`**,
and the status LED remains turned on in case of success.

If you enable `USE_TRACE`, you can follow these execution steps in the terminal logs:

```text
[INFO] Step 1: Device initialization COMPLETED.
[INFO] Step 2: DAC output voltage set to 0 mV.
[INFO] Step 2: DAC output voltage set to 1100 mV.
[INFO] Step 2: DAC output voltage set to 2200 mV.
[INFO] Step 2: DAC output voltage set to 3300 mV.
[INFO] Step 2: DAC output voltage set to 0 mV.
...
```


## __2. Example configuration__

[![Configuration Manual](doc/configure_with-ConfigurationMa.svg)](https://dev.st.com/stm32cube-docs/examples/arch-v1/en/configure/config_toc.html "An offline version is also available in the Cube firmware package.")

__DAC__: The configuration of the peripheral configures a channel of the DAC with specific parameters:

  - software trigger is enabled
  - 8-bits DAC data are used with right alignment
  - Output buffer is enabled


## __3. Hardware environment and setup__

### __3.1. Generic Setup__

No specific hardware dependencies for this example.

### __3.2. Specific board setups__

This section describes the exact hardware configurations of your project.




<details>
  <summary>On STM32C5 series.</summary>
  <details>
    <summary>On board NUCLEO-C542RC.</summary>

  |  MCU pin  |  Signal name  |  User Label   |
  |:---------:|:-------------:|:-------------:|
  |    PA5    |     GPIO      | MX_STATUS_LED |
  |    PH0    |  RCC_OSC_IN   |       -       |
  |    PH1    |  RCC_OSC_OUT  |       -       |
  |    PA2    |   USART2_TX   |       -       |
  |    PA4    |   DAC1_OUT1   |       -       |

  </details>

  <details>
    <summary>On board NUCLEO-C562RE.</summary>

  |  MCU pin  |  Signal name  |  User Label   |
  |:---------:|:-------------:|:-------------:|
  |    PA5    |     GPIO      | MX_STATUS_LED |
  |    PH0    |  RCC_OSC_IN   |       -       |
  |    PH1    |  RCC_OSC_OUT  |       -       |
  |    PA2    |   USART2_TX   |       -       |
  |    PA4    |   DAC1_OUT1   |       -       |

  </details>

  <details>
    <summary>On board NUCLEO-C5A3ZG.</summary>

  |  MCU pin  |  Signal name  |  User Label   |
  |:---------:|:-------------:|:-------------:|
  |    PA5    |     GPIO      | MX_STATUS_LED |
  |    PH0    |  RCC_OSC_IN   |       -       |
  |    PH1    |  RCC_OSC_OUT  |       -       |
  |    PA2    |   USART2_TX   |       -       |
  |    PA4    |   DAC1_OUT1   |       -       |

  </details>

  <details>
    <summary>On board NUCLEO-C5K1RC.</summary>

  |  MCU pin  |  Signal name  |  User Label   |
  |:---------:|:-------------:|:-------------:|
  |    PA5    |     GPIO      | MX_STATUS_LED |
  |    PH0    |  RCC_OSC_IN   |       -       |
  |    PH1    |  RCC_OSC_OUT  |       -       |
  |    PA2    |   USART2_TX   |       -       |
  |    PA4    |   DAC1_OUT1   |       -       |

  </details>

  <details>
    <summary>On board NUCLEO-C5Q1ZG.</summary>

  |  MCU pin  |  Signal name  |  User Label   |
  |:---------:|:-------------:|:-------------:|
  |    PA5    |     GPIO      | MX_STATUS_LED |
  |    PH0    |  RCC_OSC_IN   |       -       |
  |    PH1    |  RCC_OSC_OUT  |       -       |
  |    PA2    |   USART2_TX   |       -       |
  |    PA4    |   DAC1_OUT1   |       -       |

  </details>
</details>



## __4. Troubleshooting__

[![Troubleshooting](doc/debug_with-Troubleshooting.svg)](https://dev.st.com/stm32cube-docs/examples/arch-v1/en/debug/debug_toc.html "An offline version is also available in the Cube firmware package.")

Using the buffer feature of the DAC can impact its accuracy. To have further information about the DAC accuracy, you can
check the datasheet and the reference manual corresponding to your MCU.


## __5. See Also__

[![SeeAlso](doc/go_further_with-STM32.svg)](https://dev.st.com/stm32cube-docs/examples/arch-v1/en/more/more_toc.html "An offline version is also available in the Cube firmware package.")

- [Application Note AN4566](https://www.st.com/resource/en/application_note/an4566-how-to-extend-the-dac-performance-on-stm32-mcus.pdf): How to improve DAC performance in STM32 microcontrollers

- [Application Note AN3126](https://www.st.com/resource/en/application_note/an3126-how-to-use-dac-for-audio-and-waveform-generation-on-stm32-mcus-and-mpus.pdf): How to use DAC for audio and waveform generation in STM32 products

The documentation of the drivers of the relevant STM32 series contains more detailed information.

For instance for the STM32C5 series: [HAL documentation](https://dev.st.com/stm32cube-docs/stm32c5xx-hal-drivers/latest/en/index.html).

More information about the STM32 ecosystem can be found in the [STM32 MCU Developer Zone](https://www.st.com/content/st_com/en/stm32-mcu-developer-zone/embedded-software.html).


## __6. License__

Copyright (c) 2026 STMicroelectronics.

This software is licensed under terms that can be found in the LICENSE file in the root directory
of this software component.
If no LICENSE file comes with this software, it is provided AS-IS.
