<img src="doc/subbrand-stm32.svg" width="50" alt="STM32 Subbrand Logo"/>

# __Example: *ll_lptim_encoder*__

**Example version:** 2.0.5

[![User Manual](doc/read_the-UM.svg)](https://dev.st.com/stm32cube-docs/examples/arch-v1/en/index.html "An offline version is also available in the STM32Cube firmware package.")

How to configure the Low-Power Timer (LPTIM) peripheral in encoder mode to determine the rotation direction with minimal energy consumption.


## __1. Detailed scenario__

__Initialization phase__: At program start, the `mx_system_init()` function is called. It initializes peripherals, nonvolatile memory (flash, NVM, or external memories), MPU regions (if applicable), the system clock, and SysTick.

The application executes the following __example steps__:

__Step 1__: The application code initializes the LPTIM peripheral.

__Step 2__: Start the low-power timer encoder interface.

__End of example__: After step 2, the example is completed. However, the LPTIM encoder interface remains enabled and continues running autonomously.


## __2. Example configuration__

[![Configuration Manual](doc/configure_with-ConfigurationMa.svg)](https://dev.st.com/stm32cube-docs/examples/arch-v1/en/configure/config_toc.html "An offline version is also available in the STM32Cube firmware package.")

### __2.1. LPTIM configuration__

The encoder interface *LPTIM* is configured as follows:

- Encoder (quadrature) mode on IN1/IN2.
- External counter source; edges on inputs drive count (up or down) autonomously.
- Period set to 0xFFFF (full 16-bit range).

**_NOTE:_** LPTIM encoder mode detects transitions on both input channels to infer direction.


## __3. Hardware environment and setup__

### __3.1. Generic Setup__

To visualize the rotation direction, you need to provide a quadrature signal on `LPTIM_IN1` and `LPTIM_IN2`. (Optional functional: if no encoder hardware is available, you can generate a quadrature pattern by manually toggling two GPIO pins with a 90 phase shift.)

<!--
@startuml
@startditaa{doc/STMicroelectronics.example_ll_lptim_encoder-setup.png}

                                                          +-------------------------------+
                                                          | STM32 LPTIM_Encoder_Interface |
                                                          |                               |
           Quadrature signals -------------------------+->+ LPTIM_IN1                     |
                                     External wires       |                               |
           Quadrature signals -------------------------+->+ LPTIM_IN2                     |
                                                          |                               |
                                                          +-------------------------------+
@endditaa
@enduml
-->
![STMicroelectronics](doc/STMicroelectronics.example_ll_lptim_encoder-setup.png)

### __3.2. Specific board setups__

This section describes the exact hardware configurations of your project.

<details>
  <summary>On STM32C5 series.</summary>
  <details>
    <summary>On board NUCLEO-C542RC.</summary>

  |  MCU pin  |  Signal name  |  User Label   |
  |:---------:|:-------------:|:-------------:|
  |    PH0    |  RCC_OSC_IN   |       -       |
  |    PH1    |  RCC_OSC_OUT  |       -       |
  |    PE2    |  LPTIM1_IN2   |       -       |
  |    PA1    |  LPTIM1_IN1   |       -       |
  |    PA5    |     GPIO      | MX_STATUS_LED |

  </details>

  <details>
    <summary>On board NUCLEO-C562RE.</summary>

  |  MCU pin  |  Signal name  |  User Label   |
  |:---------:|:-------------:|:-------------:|
  |    PH0    |  RCC_OSC_IN   |       -       |
  |    PH1    |  RCC_OSC_OUT  |       -       |
  |    PE2    |  LPTIM1_IN2   |       -       |
  |    PA1    |  LPTIM1_IN1   |       -       |
  |    PA5    |     GPIO      | MX_STATUS_LED |

  </details>

  <details>
    <summary>On board NUCLEO-C5A3ZG.</summary>

  |  MCU pin  |  Signal name  |  User Label   |
  |:---------:|:-------------:|:-------------:|
  |    PH0    |  RCC_OSC_IN   |       -       |
  |    PH1    |  RCC_OSC_OUT  |       -       |
  |   PD11    |  LPTIM1_IN2   |       -       |
  |   PB10    |  LPTIM1_IN1   |       -       |
  |    PA5    |     GPIO      | MX_STATUS_LED |

  </details>
</details>





## __4. Troubleshooting__

[![Troubleshooting](doc/debug_with-Troubleshooting.svg)](https://dev.st.com/stm32cube-docs/examples/arch-v1/en/debug/debug_toc.html "An offline version is also available in the STM32Cube firmware package.")

Here are the points of attention for this specific example:

__System clock__: Ensure the system clock is configured correctly to provide accurate timing for the encoder interface.


## __5. See Also__

[![SeeAlso](doc/go_further_with-STM32.svg)](https://dev.st.com/stm32cube-docs/examples/arch-v1/en/more/more_toc.html "An offline version is also available in the STM32Cube firmware package.")

This [application note](https://www.st.com/resource/en/application_note/an4865-how-to-use-low-power-timer-lptim-on-stm32-mcus-and-mpus.pdf) explains common LPTIM usages, including timeout.

You can also refer to this other example:

- hal_lptim_encoder: same example in hal.

The documentation of the drivers of the relevant STM32 series contains more detailed information.

More information about the STM32 ecosystem can be found in the [STM32 MCU Developer Zone](https://www.st.com/content/st_com/en/stm32-mcu-developer-zone/embedded-software.html).


## __6. License__

Copyright (c) 2026 STMicroelectronics.

This software is licensed under terms that can be found in the LICENSE file in the root directory of this software component. If no LICENSE file comes with this software, it is provided AS-IS.
