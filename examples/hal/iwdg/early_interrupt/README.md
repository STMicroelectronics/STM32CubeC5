<img src="doc/subbrand-stm32.svg" width="50" alt="STM32 Subbrand Logo"/>

# __Example: *hal_iwdg_early_interrupt*__

**Example version:** 2.0.8

[![User Manual](doc/read_the-UM.svg)](https://dev.st.com/stm32cube-docs/examples/arch-v1/en/index.html "An offline version is also available in the STM32Cube firmware package.")

How to use the IWDG HAL API to refresh the watchdog, handle the early interrupt and let it trigger to reset the MCU on purpose.


## __1. Detailed scenario__

__Initialization phase__: At main program start, the `mx_system_init()` function is called. It initializes the peripherals, nonvolatile memory (such as flash memory, NVM, or external memories), MPU regions (if applicable), the system clock, and the SysTick.

The application executes the following __example steps__:

__Step 1__: Initializes the IWDG and flash/nvm by app_init(). Due to the initialization parameters, the RELOAD value corresponds to 4 seconds, and the Early Wakeup Interrupt value corresponds to 1 second after the start of the watchdog timer.

__Step 2__: The watchdog is refreshed a certain number of times (PROCESS_LOOP_NUMBER).

__Step 3__: The watchdog is not refreshed to trigger the IWDG reset.

__Step 4__: On Early wakeup interrupt, programs the flash/nvm memory by indicating the address, the data to be programmed, and its size.

__Step 5__: The watchdog reset the MCU, then reads the flash/nvm memory into a buffer and compares it with the original data.

__End of example__: After step 5, the example is completed. You can verify that the example runs properly via the user
LED and the `ExecStatus` variable.

If you enable `USE_TRACE`, you can follow these execution steps in the terminal logs:

```text
[INFO] Step 1: Device initialization COMPLETED.
[INFO] Step 2: IWDG refreshed.
[INFO] Step 2: IWDG refreshed.
[INFO] Step 2: IWDG refreshed.
[INFO] Step 3: IWDG not refreshed on purpose.
[INFO] Step 4: The memory is programmed during the interrupt.
[INFO] Step 5: Device's restart completed due to IWDG. Data verification completed.
...
```


## __2. Example configuration__

[![Configuration Manual](doc/configure_with-ConfigurationMa.svg)](https://dev.st.com/stm32cube-docs/examples/arch-v1/en/configure/config_toc.html "An offline version is also available in the STM32Cube firmware package.")

IWDG:  configuration with a reload value to have a timeout of 1 second for the watchdog.
The RELOAD value is calculated as follows: RELOAD = t(s) x f_LSI(Hz) / PRESCALER = 1000.


## __3. Hardware environment and setup__

### __3.1. Generic Setup__

The LSI frequency used for the RELOAD parameter calculation depends on the board and setup you are using:
<details>

The LSI frequency is equal to 32kHz. The value for the LSI frequency can change if you change the LSI clock divider,
which is by default equal to 1.
During the IWDG initialization, the PRESCALER is set to 32.

</details>

### __3.2. Specific board setups__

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

  </details>

  <details>
    <summary>On board NUCLEO-C562RE.</summary>

  |  MCU pin  |  Signal name  |  User Label   |
  |:---------:|:-------------:|:-------------:|
  |    PA5    |     GPIO      | MX_STATUS_LED |
  |    PH0    |  RCC_OSC_IN   |       -       |
  |    PH1    |  RCC_OSC_OUT  |       -       |
  |    PA2    |   USART2_TX   |       -       |

  </details>

  <details>
    <summary>On board NUCLEO-C5A3ZG.</summary>

  |  MCU pin  |  Signal name  |  User Label   |
  |:---------:|:-------------:|:-------------:|
  |    PA5    |     GPIO      | MX_STATUS_LED |
  |    PH0    |  RCC_OSC_IN   |       -       |
  |    PH1    |  RCC_OSC_OUT  |       -       |
  |    PA2    |   USART2_TX   |       -       |

  </details>

  <details>
    <summary>On board NUCLEO-C5K1RC.</summary>

  |  MCU pin  |  Signal name  |  User Label   |
  |:---------:|:-------------:|:-------------:|
  |    PA5    |     GPIO      | MX_STATUS_LED |
  |    PH0    |  RCC_OSC_IN   |       -       |
  |    PH1    |  RCC_OSC_OUT  |       -       |
  |    PA2    |   USART2_TX   |       -       |

  </details>

  <details>
    <summary>On board NUCLEO-C5Q1ZG.</summary>

  |  MCU pin  |  Signal name  |  User Label   |
  |:---------:|:-------------:|:-------------:|
  |    PA5    |     GPIO      | MX_STATUS_LED |
  |    PH0    |  RCC_OSC_IN   |       -       |
  |    PH1    |  RCC_OSC_OUT  |       -       |
  |    PA2    |   USART2_TX   |       -       |

  </details>
</details>





## __4. Troubleshooting__

[![Troubleshooting](doc/debug_with-Troubleshooting.svg)](https://dev.st.com/stm32cube-docs/examples/arch-v1/en/debug/debug_toc.html "An offline version is also available in the STM32Cube firmware package.")

Find below the points of attention for this specific example.

__IWDG initialization__: If the following message is displayed when the basic trace utility is used, you need to check the IWDG initialization.

```text
[ERROR] The IWDG is supposed to reset before reaching this stage due to the Step 3.
...
```

__Low reload value and the basic trace utility__: If the reload value of the watchdog is set too low whereas the basic
trace utility is used, the example behavior could be impacted due to the CPU cycles taken to generate logs in the process
loop. This value also depends on the board used and the LSI precision of the target. It is recommended to set the reload
value bigger than 60 to handle this problem or to disable the basic trace utility.


## __5. See Also__

[![SeeAlso](doc/go_further_with-STM32.svg)](https://dev.st.com/stm32cube-docs/examples/arch-v1/en/more/more_toc.html "An offline version is also available in the STM32Cube firmware package.")

You can also refer to this other example:

- hal_flash_erase_program: demonstrates how to use the FLASH peripheral to erase and program data.

The documentation of the drivers of the relevant STM32 series contains more detailed information.

For instance for the STM32C5 series: [HAL documentation](https://dev.st.com/stm32cube-docs/stm32c5xx-hal-drivers/latest/en/index.html).

More information about the STM32 ecosystem can be found in the [STM32 MCU Developer Zone](https://www.st.com/content/st_com/en/stm32-mcu-developer-zone/embedded-software.html).


## __6. License__

Copyright (c) 2026 STMicroelectronics.

This software is licensed under terms that can be found in the LICENSE file in the root directory
of this software component.
If no LICENSE file comes with this software, it is provided AS-IS.
