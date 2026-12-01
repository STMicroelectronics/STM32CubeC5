<img src="doc/subbrand-stm32.svg" width="50" alt="STM32 Subbrand Logo"/>

# __Example: *ll_wwdg_reset*__

**Example version:** 2.0.9

[![User Manual](doc/read_the-UM.svg)](https://dev.st.com/stm32cube-docs/examples/arch-v1/en/index.html "An offline version is also available in the STM32Cube firmware package.")

How to use the WWDG LL API to refresh the watchdog and let it reset the MCU on purpose.


## __1. Detailed scenario__

__Initialization phase__: At main program start, the `mx_system_init()` function is called. It initializes the peripherals, nonvolatile memory (such as flash memory, NVM, or external memories), MPU regions (if applicable), the system clock, and the SysTick.

The application executes the following __example steps__:

__Step 1__: Initializes the WWDG by app_init() with a prescaler of 128 and a window value of 0x7F.

__Step 2__: The WWDG is refreshed inside the window every 80 ms a certain number of times (PROCESS_LOOP_NUMBER).
The value passed to the LL refresh function is a raw 7-bit counter value, not a time in milliseconds.
At the maximum PCLK considered for this example (280 MHz), the configured timeout is approximately 119.8 ms,
so the common 80 ms refresh interval remains below the timeout.

__Step 3__: The counter is set to 0x3F, below the valid counter threshold 0x40, to trigger the WWDG reset.

__Step 4__: The device is restarted due to WWDG.

__End of example__: After step 4, the example is completed. You can verify that the example runs properly via the user
LED and the `ExecStatus` variable.


## __2. Example configuration__

[![Configuration Manual](doc/configure_with-ConfigurationMa.svg)](https://dev.st.com/stm32cube-docs/examples/arch-v1/en/configure/config_toc.html "An offline version is also available in the STM32Cube firmware package.")
> To ensure that the WWDG operates correctly, the application must reload the counter value within the specified window. The reload operation should occur when the counter value is between the window register value and 0x3F, and the value written to the WWDG_CR register must be between 0xFF and 0xC0.
> The WWDG_TIMEOUT value is calculated as follows: `WWDG_TIMEOUT = tPCLK x 4096 x 2^WDGTB[2:0] x (T[5:0] + 1)`


## __3. Hardware environment and setup__

### __3.1. Generic Setup__

The frequency used for the WWDG_TIMEOUT parameter calculation depends on the board and setup you are using. So, you have to be sure the WWDG can perform a timeout for your case. You can refer to the datasheet to retrieve typical timeout values configuration.
The following section provide some explanation on the maximal timeout reachable according to the series.

### __3.2. Specific board setups__

The frequency used for the WWDG_TIMEOUT parameter calculation depends on the board and setup you are using:
<details>
  <summary>On STM32C5 series.</summary>
  <details>
    <summary>Common configuration.</summary>

  With the APB prescaler set to 1, PCLK equals each board's HCLK.
    During the WWDG initialization, the WWDG_INTERNAL_DIVIDER is set to 4096, `WDGTB[2:0]` is set to 7 and `T[5:0]` is set to 63.
  The board-specific timeout calculations are listed under each board.

    &gt; After the WWDG is refreshed, it expires after the timeout corresponding to the board clock if the counter is not reloaded.

  </details>

  <details>
    <summary>On board NUCLEO-C542RC.</summary>

  For this board, PCLK is 144 MHz. The WWDG timeout is:

      &gt; WWDG_TIMEOUT = (1 / 144MHz) * 4096 * 2^7 * (63 + 1) = 233.017 ms.

  |  MCU pin  |  Signal name  |  User Label   |
  |:---------:|:-------------:|:-------------:|
  |    PH0    |  RCC_OSC_IN   |       -       |
  |    PH1    |  RCC_OSC_OUT  |       -       |
  |    PA5    |     GPIO      | MX_STATUS_LED |

  </details>

  <details>
    <summary>On board NUCLEO-C562RE.</summary>

  For this board, PCLK is 144 MHz. The WWDG timeout is:

      &gt; WWDG_TIMEOUT = (1 / 144MHz) * 4096 * 2^7 * (63 + 1) = 233.017 ms.

  |  MCU pin  |  Signal name  |  User Label   |
  |:---------:|:-------------:|:-------------:|
  |    PH0    |  RCC_OSC_IN   |       -       |
  |    PH1    |  RCC_OSC_OUT  |       -       |
  |    PA5    |     GPIO      | MX_STATUS_LED |

  </details>

  <details>
    <summary>On board NUCLEO-C5A3ZG.</summary>

  For this board, PCLK is 144 MHz. The WWDG timeout is:

      &gt; WWDG_TIMEOUT = (1 / 144MHz) * 4096 * 2^7 * (63 + 1) = 233.017 ms.

  |  MCU pin  |  Signal name  |  User Label   |
  |:---------:|:-------------:|:-------------:|
  |    PH0    |  RCC_OSC_IN   |       -       |
  |    PH1    |  RCC_OSC_OUT  |       -       |
  |    PA5    |     GPIO      | MX_STATUS_LED |

  </details>

  <details>
    <summary>On board NUCLEO-C5K1RC.</summary>

  |  MCU pin  |  Signal name  |  User Label   |
  |:---------:|:-------------:|:-------------:|
  |    PH0    |  RCC_OSC_IN   |       -       |
  |    PH1    |  RCC_OSC_OUT  |       -       |
  |    PA5    |     GPIO      | MX_STATUS_LED |

  For this board, PCLK is 200 MHz. The WWDG timeout is:

      &gt; WWDG_TIMEOUT = (1 / 200MHz) * 4096 * 2^7 * (63 + 1) = 167.77 ms.

  </details>

  <details>
    <summary>On board NUCLEO-C5Q1ZG.</summary>

  For this board, PCLK is 200 MHz. The WWDG timeout is:

      &gt; WWDG_TIMEOUT = (1 / 200MHz) * 4096 * 2^7 * (63 + 1) = 167.77 ms.

  |  MCU pin  |  Signal name  |  User Label   |
  |:---------:|:-------------:|:-------------:|
  |    PH0    |  RCC_OSC_IN   |       -       |
  |    PH1    |  RCC_OSC_OUT  |       -       |
  |    PA5    |     GPIO      | MX_STATUS_LED |

  </details>
</details>

</details>


## __4. Troubleshooting__

[![Troubleshooting](doc/debug_with-Troubleshooting.svg)](https://dev.st.com/stm32cube-docs/examples/arch-v1/en/debug/debug_toc.html "An offline version is also available in the STM32Cube firmware package.")

Attention: The refresh interval must be shorter than the WWDG timeout, which depends on PCLK and the configured prescaler and counter values.


## __5. See Also__

[![SeeAlso](doc/go_further_with-STM32.svg)](https://dev.st.com/stm32cube-docs/examples/arch-v1/en/more/more_toc.html "An offline version is also available in the STM32Cube firmware package.")

This [application note](https://www.st.com/resource/en/application_note/an5701-introduction-to-stm32cube-mcu-package-examples-for-stm32u5-mcus.pdf)
explains further this WWDG feature.

The documentation of the drivers of the relevant STM32 series contains more detailed information.

For instance for the STM32C5 series: [HAL documentation](https://dev.st.com/stm32cube-docs/stm32c5xx-hal-drivers/latest/en/index.html).

More information about the STM32 ecosystem can be found in the [STM32 MCU Developer Zone](https://www.st.com/content/st_com/en/stm32-mcu-developer-zone/embedded-software.html).


## __6. License__

Copyright (c) 2026 STMicroelectronics.

This software is licensed under terms that can be found in the LICENSE file in the root directory
of this software component.
If no LICENSE file comes with this software, it is provided AS-IS.
