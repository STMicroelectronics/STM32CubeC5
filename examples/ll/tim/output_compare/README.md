<img src="doc/subbrand-stm32.svg" width="50" alt="STM32 Subbrand Logo"/>

# __Example: *ll_tim_output_compare*__

**Example version:** 2.0.8

[![User Manual](doc/read_the-UM.svg)](https://dev.st.com/stm32cube-docs/examples/arch-v1/en/index.html "An offline version is also available in the STM32Cube firmware package.")

How to configure a timer to generate two PWM signals of same frequency in output compare toggle mode with delays between them using LL API.


## __1. Detailed scenario__

This scenario demonstrates how to configure a timer to generate two signals PWM in output compare toggle mode with delays between them using the same frequency using LL API.

__Initialization phase__: At main program start, the `mx_system_init()` function is called. It initializes the peripherals, nonvolatile memory (such as flash memory, NVM, or external memories), MPU regions (if applicable), the system clock, and the SysTick.

The application executes the following __example steps__:

__Step 1__: Initializes the timer's input clock, counter clock, output clock, output channels and the GPIO pins.

__Step 2__: Starts the timer in Output Capture Toggle mode for the two channels.

__End of example__: If no error occurs, the PWM signal is generated indefinitely.


## __2. Example configuration__

[![Configuration Manual](doc/configure_with-ConfigurationMa.svg)](https://dev.st.com/stm32cube-docs/examples/arch-v1/en/configure/config_toc.html "An offline version is also available in the STM32Cube firmware package.")

### __2.1. Timer configuration:__

The *TIM* is configured as follows:

- The timer channels (say '1x' and '2x') are configured in Output Compare Toggle mode.
- The timer prescaler is configured to set the timer counter clock to 1 MHz (period: 1ms).
- To obtain a delay of 250 microseconds between two signals, the Output Compare (OC) toggle frequencies are configured as follows:
  TIM_CCR register value is equal to 1 for channel 1x
  TIM_CCR register value is equal to 251 for channel 2x
- The toggle of output signal frequency is configured at 1000 Hz. Thus output signal frequency is 500Hz.
- The output signal will be a 50% PWM, which is implicit with OC toggle static configuration.
- The toggle frequency is twice the PWM frequency because the signal toggles twice per PWM period (once for the high phase and once for the low phase).

 _Note that:_

  - The timer configuration depends on the timer peripheral input clock, which is derived from the system clock tree.
  - In the context of Output Compare Toggle mode, it is essential to ensure that the Capture Compare Register (TIM_CCRx) values are lower than the ARR value. This is because the TIM_CCRx values dictate the points at which the output signal toggles (from high to low or low to high).
So, it is required to define the system clock configuration and to determine the timer input clock before defining the timer configuration.

The system clock configuration is specific to each STM32 MCU (see section [Hardware environment and setup](#3-hardware-environment-and-setup)).

#### __2.1.1. Output Compare Toggle frequency configuration:__

The Auto-Reload Register (ARR) defines the period of the timer counter. It determines how many timer counter clock (tim_cnt_ck) cycles occur before the counter resets to zero. The ARR value can be calculated using the following formula:

    PWM period = tim_cnt_ck period * 2 * (ARR + 1)
    PWM frequency = tim_cnt_ck frequency / (2 * (ARR + 1))
    ARR = (tim_cnt_ck frequency / (2 * PWM frequency)) - 1

In Output Compare Toggle mode, the output signal toggles (from high to low or low to high) each time the counter reaches the TIM_CCRx value. Therefore, the toggle frequency can be calculated as half of the update rate because it takes two toggles to complete one full PWM cycle.

As Output compare preload is enabled, the pulse value is taken into account at the next update event (UEV), which occurs when the counter reaches the ARR or CRR value. To correctly synchronize both channels, the TIM_CCRx value is set to 1 (not 0) to trigger an update event on the first timer loop.

Output compare toggle timing diagram:

![Timing Diagram](doc/TimingDiagram_plantUML.svg)

<details>

  <summary>Numerical calculations:</summary>
    The timer's counter clock is set to 1MHz (see prescaler computation in section [Hardware environment and setup](#3-hardware-environment-and-setup))
    To set a PWM frequency to 500 Hz with a 1MHz timer counter clock:

      ARR = (1MHz / (2 * 500Hz)) - 1 = 999

    The delay between two signals is calculated as follows:

      Delay = (TIM_CCRz - TIM_CCRy) / tim_cnt_ck (Where TIM_CCRz for channel 1x and TIM_CCRy for channel 2x)
      Delay = (251 - 1) / 1000000
      Delay = 250 us

</details>

 _Note that:_

  - _A counter counts clock cycles from 0 to the ARR value, so (ARR + 1) clock cycles are counted._
  - _A Prescaler register allows to divide a clock like tim_cnt_ck by 1 to 65536 but can only have values from 0 to 65535. So, when the TIM_PSC register value is N, the clock is divided by N + 1._


## __3. Hardware environment and setup__

### __3.1. Generic Setup__

The PWM signals generated by the timer channels can be displayed by connecting an oscilloscope to the corresponding board connectors.

### __3.2. Specific board setups__

This section focuses on the clock settings as this is critical to obtain the desired signals PWM in output compare mode.

<details>
  <summary>On STM32C5 series.</summary>
  <details>
    <summary>Common configuration.</summary>

  Timer's counter clock configuration with prescalers and APB prescalers set to 1:

    - The AHB clock (HCLK) and system core clock are set to system clock (SYSCLK).
    - The timer's internal input clock (tim_ker_ck) is set to its respective APB clock (PCLK).

      tim_ker_ck = PCLK = HCLK = SYSCLK (system clock)

      So, tim_ker_ck = HCLK in Hz

  To obtain the timer's counter clock frequency (tim_cnt_ck), the timer prescaler register (TIM_PSC) is computed as follows:

      TIM_PSC = (HCLK / tim_cnt_ck ) - 1
    <!--
@startuml
@startditaa{doc/stm32c5_peripherals_clocks.png}
  +---------+
  | clock   |
  | source  |
  | control |
  +---+-----+
  |
  ++-\
--+  |
  |  |
  |  |
--+  |           +---------------+        +--------------+
  |  |  SYSCLCK  |  AHB          |  HCLK  |  APBx        |  PCLKx
  |  +-----------+  PRESC        +----+---+  PRESC       +--------------------------------
--+  |           |  / 1,2,...512 |    |   | / 1,2,4,8,16 |          To APBx peripherals
  |  |           +---------------+    |   +--------------+
  |  |                                |
--+  |                                +---------------------------------------------------
  |  |                                                                          To TIMx
  +--/
@endditaa
@enduml
-->
  ![clocks](doc/stm32c5_peripherals_clocks.png)

In this configuration:

  - The timer counter clock is set to 1 MHz.

For each board, use its configured HCLK to calculate the timer prescaler:

      timer_prescaler = (HCLK / 1 MHz) - 1

  </details>

  <details>
    <summary>On board NUCLEO-C542RC.</summary>

  |  MCU pin  |  Signal name  |  User Label   |
  |:---------:|:-------------:|:-------------:|
  |    PH0    |  RCC_OSC_IN   |       -       |
  |    PH1    |  RCC_OSC_OUT  |       -       |
  |   PB10    |   TIM2_CH3    |       -       |
  |    PB3    |   TIM2_CH2    |       -       |
  |    PA5    |     GPIO      | MX_STATUS_LED |

  For this board, HCLK is 144 MHz. The timer prescaler is:

      timer_prescaler = (144 MHz / 1 MHz) - 1 = 143

  </details>

  <details>
    <summary>On board NUCLEO-C562RE.</summary>

  |  MCU pin  |  Signal name  |  User Label   |
  |:---------:|:-------------:|:-------------:|
  |    PH0    |  RCC_OSC_IN   |       -       |
  |    PH1    |  RCC_OSC_OUT  |       -       |
  |   PB10    |   TIM2_CH3    |       -       |
  |    PB3    |   TIM2_CH2    |       -       |
  |    PA5    |     GPIO      | MX_STATUS_LED |

  For this board, HCLK is 144 MHz. The timer prescaler is:

      timer_prescaler = (144 MHz / 1 MHz) - 1 = 143

  </details>

  <details>
    <summary>On board NUCLEO-C5A3ZG.</summary>

  |  MCU pin  |  Signal name  |  User Label   |
  |:---------:|:-------------:|:-------------:|
  |    PH0    |  RCC_OSC_IN   |       -       |
  |    PH1    |  RCC_OSC_OUT  |       -       |
  |   PB10    |   TIM2_CH3    |       -       |
  |    PB3    |   TIM2_CH2    |       -       |
  |    PA5    |     GPIO      | MX_STATUS_LED |

  For this board, HCLK is 144 MHz. The timer prescaler is:

      timer_prescaler = (144 MHz / 1 MHz) - 1 = 143

  </details>

  <details>
    <summary>On board NUCLEO-C5K1RC.</summary>

  |  MCU pin  |  Signal name  |  User Label   |
  |:---------:|:-------------:|:-------------:|
  |    PH0    |  RCC_OSC_IN   |       -       |
  |    PH1    |  RCC_OSC_OUT  |       -       |
  |   PA10    |   TIM2_CH3    |       -       |
  |    PA1    |   TIM2_CH2    |       -       |
  |    PA5    |     GPIO      | MX_STATUS_LED |

  For this board, HCLK is 200 MHz. The timer prescaler is:

      timer_prescaler = (200 MHz / 1 MHz) - 1 = 199

  </details>

  <details>
    <summary>On board NUCLEO-C5Q1ZG.</summary>

  |  MCU pin  |  Signal name  |  User Label   |
  |:---------:|:-------------:|:-------------:|
  |    PH0    |  RCC_OSC_IN   |       -       |
  |    PH1    |  RCC_OSC_OUT  |       -       |
  |   PB10    |   TIM2_CH3    |       -       |
  |    PB3    |   TIM2_CH2    |       -       |
  |    PA5    |     GPIO      | MX_STATUS_LED |

  For this board, HCLK is 200 MHz. The timer prescaler is:

    timer_prescaler = (200 MHz / 1 MHz) - 1 = 199

  </details>
</details>

</details>


## __4. Troubleshooting__

[![Troubleshooting](doc/debug_with-Troubleshooting.svg)](https://dev.st.com/stm32cube-docs/examples/arch-v1/en/debug/debug_toc.html "An offline version is also available in the STM32Cube firmware package.")

Here are the points of attention for this specific example:

- The timer clock is dependent of the clock configuration, so changing the CPU clock or clock peripheral bus clock affects the PWM frequency and the delay.


## __5. See Also__

[![SeeAlso](doc/go_further_with-STM32.svg)](https://dev.st.com/stm32cube-docs/examples/arch-v1/en/more/more_toc.html "An offline version is also available in the STM32Cube firmware package.")

This [General-purpose timer cookbook for STM32 microcontrollers (ref. AN4776)](https://www.st.com/resource/en/application_note/an4776-how-to-use-general-purpose-timer-peripheral-on-stm32-mcus.pdf) provides a simple and clear description of the basic features and operating modes of the STM32 general-purpose timer peripherals.

This [STM32 cross-series timer overview (ref. AN4013)](https://www.st.com/resource/en/application_note/an4013-introduction-to-timers-for-stm32-mcus.pdf) presents an overview of the timer peripherals for the STM32 product series.

More information about the STM32Cube Drivers can be found in the drivers' user manual of the STM32 series you are using.

More information about the STM32 ecosystem can be found in the [STM32 MCU Developer Zone](https://www.st.com/content/st_com/en/stm32-mcu-developer-zone/embedded-software.html).


## __6. License__

Copyright (c) 2026 STMicroelectronics.

This software is licensed under terms that can be found in the LICENSE file in the root directory
of this software component.
If no LICENSE file comes with this software, it is provided AS-IS.
