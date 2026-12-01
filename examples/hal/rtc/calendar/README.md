<img src="doc/subbrand-stm32.svg" width="50" alt="STM32 Subbrand Logo"/>

# __Example: *hal_rtc_calendar*__

**Example version:** 2.0.8

[![User Manual](doc/read_the-UM.svg)](https://dev.st.com/stm32cube-docs/examples/arch-v1/en/index.html "An offline version is also available in the STM32Cube firmware package.")

How to configure the RTC calendar through the HAL API.


## __1. Detailed scenario__

__Initialization phase__: At main program start, the `mx_system_init()` function is called. It initializes the peripherals, nonvolatile memory (such as flash memory, NVM, or external memories), MPU regions (if applicable), the system clock, and the SysTick.

The application executes the following __example steps__:

__Step 1__: The applicative code initializes the RTC instance and configures it with the initial date and time of the calendar.

__Step 2__: Displays the updated time and date.

__Step 3__: Checks for RTC Reset Type

       - On Power-On Reset without a Battery Connected to the VBAT Pin: The RTC is reset and the configuration is lost.
 
       - In any other Reset situation: The RTC stay active and the configuration is not lost. The Current time and date are updated and displayed on the terminal.

__End of example__: This example is repeated endlessly (The Current time and date are updated and displayed on the terminal).
You can verify that the example runs properly via the status LED.
When enabling use trace, it will printf the time, date and a message for the type of reset that occurred.

If you enable `USE_TRACE`, you can follow these execution steps in the terminal logs:

```text
[INFO] Step 1: The RTC instance is initialized and the calendar time and date are set.
[INFO] Step 2: Time: 12:00:00
[INFO] Step 2: Date: 07-31-2026
[INFO] Step 3: Power On Reset occurred
[INFO] Step 3: Reset occurred
...
```


## __2. Example configuration__

[![Configuration Manual](doc/configure_with-ConfigurationMa.svg)](https://dev.st.com/stm32cube-docs/examples/arch-v1/en/configure/config_toc.html "An offline version is also available in the STM32Cube firmware package.")

This example demonstrates the following peripheral:

__RTC__:

The RTC is configured with asynchronous and synchronous prescalers so that the calendar is updated at 1Hz (every second).
The RTC source is the LSE oscillator, when available, for a better precision (otherwise LSI).
The RTC calendar is configured in Binary Coded Decimal (BCD) mode, with a 24 hours format.
Subseconds are not used in this example.


## __3. Hardware environment and setup__

### __3.1. Generic Setup__

It is possible to connect VBAT Pin to an External Power Supply (Battery).

### __3.2. Specific board setups__

<details>
  <summary>On STM32C5 series.</summary>
  <details>
    <summary>On board NUCLEO-C542RC.</summary>

  |  MCU pin  |  Signal name  |  User Label   |
  |:---------:|:-------------:|:-------------:|
  |    PA5    |     GPIO      | MX_STATUS_LED |
  |   PC15    | RCC_OSC32_OUT |       -       |
  |   PC14    | RCC_OSC32_IN  |       -       |
  |    PH0    |  RCC_OSC_IN   |       -       |
  |    PH1    |  RCC_OSC_OUT  |       -       |
  |    PA2    |   USART2_TX   |       -       |

  </details>

  <details>
    <summary>On board NUCLEO-C562RE.</summary>

  |  MCU pin  |  Signal name  |  User Label   |
  |:---------:|:-------------:|:-------------:|
  |    PA5    |     GPIO      | MX_STATUS_LED |
  |   PC15    | RCC_OSC32_OUT |       -       |
  |   PC14    | RCC_OSC32_IN  |       -       |
  |    PH0    |  RCC_OSC_IN   |       -       |
  |    PH1    |  RCC_OSC_OUT  |       -       |
  |    PA2    |   USART2_TX   |       -       |

  </details>

  <details>
    <summary>On board NUCLEO-C5A3ZG.</summary>

  |  MCU pin  |  Signal name  |  User Label   |
  |:---------:|:-------------:|:-------------:|
  |    PA5    |     GPIO      | MX_STATUS_LED |
  |   PC15    | RCC_OSC32_OUT |       -       |
  |   PC14    | RCC_OSC32_IN  |       -       |
  |    PH0    |  RCC_OSC_IN   |       -       |
  |    PH1    |  RCC_OSC_OUT  |       -       |
  |    PA2    |   USART2_TX   |       -       |

  </details>

  <details>
    <summary>On board NUCLEO-C5K1RC.</summary>

  |  MCU pin  |  Signal name  |  User Label   |
  |:---------:|:-------------:|:-------------:|
  |    PA5    |     GPIO      | MX_STATUS_LED |
  |   PC15    | RCC_OSC32_OUT |       -       |
  |   PC14    | RCC_OSC32_IN  |       -       |
  |    PH0    |  RCC_OSC_IN   |       -       |
  |    PH1    |  RCC_OSC_OUT  |       -       |
  |    PA2    |   USART2_TX   |       -       |

  </details>

  <details>
    <summary>On board NUCLEO-C5Q1ZG.</summary>

  |  MCU pin  |  Signal name  |  User Label   |
  |:---------:|:-------------:|:-------------:|
  |    PA5    |     GPIO      | MX_STATUS_LED |
  |   PC15    | RCC_OSC32_OUT |       -       |
  |   PC14    | RCC_OSC32_IN  |       -       |
  |    PH0    |  RCC_OSC_IN   |       -       |
  |    PH1    |  RCC_OSC_OUT  |       -       |
  |    PA2    |   USART2_TX   |       -       |

  </details>
</details>





## __4. Troubleshooting__

[![Troubleshooting](doc/debug_with-Troubleshooting.svg)](https://dev.st.com/stm32cube-docs/examples/arch-v1/en/debug/debug_toc.html "An offline version is also available in the STM32Cube firmware package.")

Here are the points of attention for this specific example:

__RTC kernel clock__: The RTC kernel clock is usually the LSE at 32.768 kHz although it is possible to select other clock sources in the RCC (refer to RCC for more details). Some functions are not available in some low-power modes or VBAT when the selected clock is not LSE.

__LSI clock__: In case LSI is used instead of LSE, prescaler should be recomputed to guaranty 1Hz calendar update.

__HAL API Counting Base__: The HAL API uses a sexagesimal (base-60) system for minutes and seconds, a range of 0-12 or 0-24 for hours, and a range of 0-999 for milliseconds and microseconds.

```c
   rtc_time.min = 20U;  /* 20 minutes */
```


## __5. See Also__

[![SeeAlso](doc/go_further_with-STM32.svg)](https://dev.st.com/stm32cube-docs/examples/arch-v1/en/more/more_toc.html "An offline version is also available in the STM32Cube firmware package.")

- [Application Note AN4759](https://www.st.com/resource/en/application_note/an4759-introduction-to-using-the-hardware-real-time-clock-rtc-and-the-tamper-management-unit-tamp-for-stm32-mcus.pdf): Using the hardware real-time clock (RTC) and the tamper management unit
(TAMP) with STM32 microcontrollers

- [Application Note AN3371](https://www.st.com/resource/en/application_note/an3371-using-the-hardware-real-time-clock-rtc-in-stm32-f0-f2-f3-f4-and-l1-series-of-mcus.pdf): Using the hardware real-time clock (RTC) in STM32F0, F2, F3, F4 and L1 series of MCUs

More information about the STM32Cube Drivers can be found in the drivers' user manual of the STM32 series you are using.

For instance for the STM32C5 series: [HAL documentation](https://dev.st.com/stm32cube-docs/stm32c5xx-hal-drivers/latest/en/index.html).

More information about the STM32 ecosystem can be found in the [STM32 MCU Developer Zone](https://www.st.com/content/st_com/en/stm32-mcu-developer-zone/embedded-software.html).


## __6. License__

Copyright (c) 2026 STMicroelectronics.

This software is licensed under terms that can be found in the LICENSE file in the root directory
of this software component.
If no LICENSE file comes with this software, it is provided AS-IS.
