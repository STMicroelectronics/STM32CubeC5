<img src="doc/subbrand-stm32.svg" width="50" alt="STM32 Subbrand Logo"/>

# __Example: *hal_tim_pwm_input*__

**Example version:** 2.0.8

[![User Manual](doc/read_the-UM.svg)](https://dev.st.com/stm32cube-docs/examples/arch-v1/en/index.html "An offline version is also available in the STM32Cube firmware package.")

How to configure the TIM peripheral in PWM input mode to measure the frequency and duty cycle of an external signal.


## __1. Detailed scenario__

The external signal is received on a timer's input pin, and is routed to two capture/compare registers:

- CCRx measures the period of the signal,
- CCRy measures the duty cycle of the signal.

__Initialization phase__: At main program start, the `mx_system_init()` function is called. It initializes the peripherals, nonvolatile memory (such as flash memory, NVM, or external memories), MPU regions (if applicable), the system clock, and the SysTick.

__Step 1__: Initializes the GPIO and the TIM for PWM input measurement.

  - The timer's internal input clock (tim_ker_ck) is initialized.
  - The timer's counter clock is then configured by setting the appropriate prescaler value.
  - The timer mode is set to "combined reset + trigger mode".
  - The GPIO pin is associated with the timer through an alternate function.
  - Two timer channels are set up to use the same GPIO pin. One channel is responsible for detecting rising edges, while the other channel handles falling edge detection.

__Step 2__: Starts the timer in input capture mode for the two channels.

__Step 3__: The input capture interrupt computes the frequency and the duty cycle on each rising edge of the external input signal.

__Step 4__:  Logs the value of the frequency and the duty cycle of the external PWM signal (if `USE_TRACE` is enabled).
  The displayed value is always the latest measured value.
  Returns to step 3 indefinitely if no error occurs.

__End of example__: As long as no error occurs, the steps 3 to 4 run in an infinite loop.


## __2. Example configuration__

[![Configuration Manual](doc/configure_with-ConfigurationMa.svg)](https://dev.st.com/stm32cube-docs/examples/arch-v1/en/configure/config_toc.html "An offline version is also available in the STM32Cube firmware package.")

### __2.1. Timer configuration:__

This example demonstrates the following peripherals:

__TIM__:
The timer is configured in PWM input mode with two coupled channels, both mapped to the same GPIO for input capture. The edge detector generates two signals (tim_tixfp1 and tim_tixfp2), which are routed to these channels.
The channels depend on the MCU in use:

  - Either channel 1 coupled with channel 2,

  - Or channel 3 coupled with channel 4.

On rising edge detection, the selected trigger input (tim_trgi) reinitializes the counter, generates an update event, and restarts the counting. This behavior is the "combined reset + trigger mode".

The first capture compare register (CCRx) triggered polarity is set to rising edge. It captures the timing since the last rising edge to measure the period duration.

The second capture compare register (CCRy) triggered polarity is set to falling edge. It captures the timing since the last rising edge to measure the HIGH state duration.

The period value is set to 0xFFFF as it is the maximal value possible for a timer with a 16bits counter.

The timer's internal input clock (tim_ker_ck) depends on the selected timer clock source and the active clock-tree configuration.

The timer counter clock (tim_cnt_ck) is computed from the active timer handle:

    tim_cnt_ck = HAL_TIM_GetClockFreq(htim) / (HAL_TIM_GetPrescaler(htim) + 1U)

`HAL_TIM_GetClockFreq()` returns the timer's peripheral clock, including the active RCC/APB configuration. `HAL_TIM_GetPrescaler()` returns the programmed timer prescaler value.

To measure a low-frequency PWM signal without timer overflow, the timer counter clock must be low enough so that one full signal period fits within the timer counter range.

For a signal frequency f_pwm and a timer with a maximum counter value TIM_CNT_max, the following condition must be satisfied:

      tim_cnt_ck <= f_pwm x (TIM_CNT_max + 1)

For a 16-bit timer measuring a 50 Hz PWM signal:

      tim_cnt_ck <= 50 x (0xFFFF + 1)
      tim_cnt_ck <= 50 x 65536
      tim_cnt_ck <= 3.2768 MHz

The timer prescaler must therefore be selected so that the timer counter clock does not exceed 3.2768 MHz.

__GPIO__:

We configure the GPIO pin as a timer channel pin, thanks to the appropriate alternate function.

### __2.2. Input PWM frequency configuration:__

__Measurement principle__:

The purpose of the PWM input configuration is to analyze an incoming PWM signal frequency and duty cycle.

<details>
<summary>PWM analysis mode</summary>

  The timer's input channel receives the external signal through the associated GPIO.

  On a rising edge detection, the timer counter value (TIM_CNT) is saved into the first capture compare register (CCRx), then it is reset.

  On a falling edge detection, the timer counter value (TIM_CNT) is saved into the second capture compare register (CCRy), and it is not reset.

  The measurements are made in number of the timer's counter clock cycles:

  - CCRx stores the time between two rising edges, giving the period of the signal.
  - CCRy stores the duration for which the signal remains in the HIGH state.

  This gives the following mathematical relations:

    Signal's period in seconds = period of the timer's counter in seconds * CCRx
    Signal's frequency in Hz = 1 / (period of the timer's counter in seconds * CCRx)

  And the frequency of the timer's counter in Hz is the timer's counter clock. So, this gives:

    Signal's frequency in Hz = timer's counter clock in Hz / CCRx

  Duty cycle is the ratio between the duration for which the signal is in HIGH state (CCRy) to the period of the signal (CCRx). This gives this mathematical formula:

    Signal's duty cycle in % = (CCRy * 100) / CCRx

  ![pwm_input_mode_timing](doc/pwm_input_mode_timing.svg)

</details>

 __Measurement precision__:

The timer clock is limiting the measurable input frequency and measurement accuracy.

<details>
<summary>PWM precision</summary>
  The measured frequency and duty cycle precision depend on the timer settings.
  The timer counts in number of counter's clock cycles (values stored in CCRx and CCRy).
  The clock and the signal edge might not be perfectly aligned, leading to a potential counting error of +/- 1.

  The measurement precision is the ratio of the timer's counter clock frequency (tim_cnt_ck) to the frequency of the PWM signal (F_m).

    precision = tim_cnt_ck / F_m

  The precision cannot exceed the resolution provided by the timer's clock frequency.
  For a measured frequency of F_m Hz, the precision in % is 100 / CCRx.

  For example, for an external PWM signal with a frequency of 40 MHz and the tim_cnt_ck set to 80 MHz:

  - The period of the PWM signal is 25 ns.
  - The period of the tim_cnt_ck is 12.5 ns.

  The period of the PWM signal represents two timer's counter clock cycles (CCRx=2).
  This gives a precision of 50%.

  To achieve a precision p, the value of CCRx must be greater than 100 / p.

  For instance, to reach a duty cycle precision of 5%, the measured PWM period should contain at least 20 timer counts.

  This means that the timer counter clock frequency should be at least 20 times higher than the frequency of the external signal being measured. However, for low-frequency signals, the counter clock must also be low enough to prevent timer overflow when using a 16-bit timer.

  > **_CONCLUSION_**: By ensuring that the timer's clock frequency is much higher than the frequency of the PWM signal, you can minimize the impact of the +/- 1 count uncertainty.

</details>

<details>
<summary>Minimal measurable signal frequency</summary>

  When the clock frequency of the external signal is slow enough, the TIM counter can overflow and
  this example does not handle overflow.

  The time to reach the overflow is:

    Overflow period in seconds = (Max TIM_CNT value) / (tim_cnt_ck in Hz)
    Minimum measurable frequency = (tim_cnt_ck in Hz) / (Max TIM_CNT value)

   Maximum TIM_CNT value:

   - 32-bit timer: 0xFFFFFFFF

   - 16-bit timer: 0xFFFF
  Example calculation:

    For a 32-bit timer with tim_cnt_ck = 1 MHz:
    Minimum Measurable Frequency in Hz = 1000000 Hz / 0xFFFFFFFF
    This is approximately 0.00023 Hz
    For a 16-bit timer with tim_cnt_ck = 1 MHz:
    Minimum Measurable Frequency in Hz = 1000000 Hz / 0xFFFF
    This is approximately 15 Hz

</details>


## __3. Hardware environment and setup__

### __3.1. Generic Setup__

The timer configuration depends on the timer's input clock.
This clock is derived from the system clock tree.
So, the system clock configuration is a critical setup step.

### __3.2. Specific board setups__

<details>
  <summary>On STM32C5 series.</summary>
  <details>
    <summary>Common configuration.</summary>

  Timer's counter clock configuration with prescalers set to 1:

    - The AHB clock (HCLK) and system core clock are set to system clock (SYSCLK).

      tim_ker_ck = HCLK = SYSCLK (system clock)

      So, tim_ker_ck = HCLK in Hz

  To obtain the timer's counter clock frequency (tim_cnt_ck), the timer prescaler register (TIM_PSC) is computed as follows:

      TIM_PSC = (HCLK / tim_cnt_ck ) - 1
    <!--
@startuml
@startditaa{doc/stm32c5_peripherals_clocks.png}

           +---------------+
  SYSCLCK  |  AHB          |  HCLK
  ---------+  PRESC        +----+------------------ To TIMx
  |  / 1,2,...512 |
           +---------------+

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
  |    PA5    |     GPIO      | MX_STATUS_LED |
  |    PH0    |  RCC_OSC_IN   |       -       |
  |    PH1    |  RCC_OSC_OUT  |       -       |
  |    PA2    |   USART2_TX   |       -       |
  |    PA8    |   TIM1_CH1    |       -       |

  For this board, HCLK is 144 MHz. The timer prescaler is:

      timer_prescaler = (144 MHz / 1 MHz) - 1 = 143

  </details>

  <details>
    <summary>On board NUCLEO-C562RE.</summary>

  |  MCU pin  |  Signal name  |  User Label   |
  |:---------:|:-------------:|:-------------:|
  |    PA5    |     GPIO      | MX_STATUS_LED |
  |    PH0    |  RCC_OSC_IN   |       -       |
  |    PH1    |  RCC_OSC_OUT  |       -       |
  |    PA2    |   USART2_TX   |       -       |
  |    PA8    |   TIM1_CH1    |       -       |

  For this board, HCLK is 144 MHz. The timer prescaler is:

      timer_prescaler = (144 MHz / 1 MHz) - 1 = 143

  </details>

  <details>
    <summary>On board NUCLEO-C5A3ZG.</summary>

  |  MCU pin  |  Signal name  |  User Label   |
  |:---------:|:-------------:|:-------------:|
  |    PA5    |     GPIO      | MX_STATUS_LED |
  |    PH0    |  RCC_OSC_IN   |       -       |
  |    PH1    |  RCC_OSC_OUT  |       -       |
  |    PA2    |   USART2_TX   |       -       |
  |    PA8    |   TIM1_CH1    |       -       |

  For this board, HCLK is 144 MHz. The timer prescaler is:

      timer_prescaler = (144 MHz / 1 MHz) - 1 = 143

  </details>

  <details>
    <summary>On board NUCLEO-C5K1RC.</summary>

  |  MCU pin  |  Signal name  |  User Label   |
  |:---------:|:-------------:|:-------------:|
  |    PA5    |     GPIO      | MX_STATUS_LED |
  |    PH0    |  RCC_OSC_IN   |       -       |
  |    PH1    |  RCC_OSC_OUT  |       -       |
  |    PA2    |   USART2_TX   |       -       |
  |    PC6    |   TIM8_CH1    |       -       |

  For this board, HCLK is 200 MHz. The timer prescaler is:

      timer_prescaler = (200 MHz / 1 MHz) - 1 = 199

  </details>

  <details>
    <summary>On board NUCLEO-C5Q1ZG.</summary>

  |  MCU pin  |  Signal name  |  User Label   |
  |:---------:|:-------------:|:-------------:|
  |    PA5    |     GPIO      | MX_STATUS_LED |
  |    PH0    |  RCC_OSC_IN   |       -       |
  |    PH1    |  RCC_OSC_OUT  |       -       |
  |    PA2    |   USART2_TX   |       -       |
  |    PC6    |   TIM8_CH1    |       -       |

  For this board, HCLK is 200 MHz. The timer prescaler is:

    timer_prescaler = (200 MHz / 1 MHz) - 1 = 199

  </details>
</details>



</details>


## __4. Troubleshooting__

[![Troubleshooting](doc/debug_with-Troubleshooting.svg)](https://dev.st.com/stm32cube-docs/examples/arch-v1/en/debug/debug_toc.html "An offline version is also available in the STM32Cube firmware package.")

Here are the points of attention for this specific example:

__System clock__: The timer clock depends on the system clock configuration. Changing the CPU clock or the peripheral bus' clock affects the PWM frequency and duty cycle.

__Timer counter clock__:Make sure the timer prescaler is properly selected for the expected PWM frequency range. A lower prescaler increases the timer counter clock and improves measurement precision by providing more counter increments per PWM period, but it can also cause timer overflow for low-frequency signals.


## __5. See Also__

[![SeeAlso](doc/go_further_with-STM32.svg)](https://dev.st.com/stm32cube-docs/examples/arch-v1/en/more/more_toc.html "An offline version is also available in the STM32Cube firmware package.")

You can also refer to this other example:

- hal_tim_pwm_output.

This [General-purpose timer cookbook for STM32 microcontrollers (ref. AN4776)](https://www.st.com/resource/en/application_note/an4776-how-to-use-general-purpose-timer-peripheral-on-stm32-mcus.pdf) provides a simple and clear description of the basic features and operating modes of the STM32 general-purpose timer peripherals.

This [STM32 cross-series timer overview (ref. AN4013)](https://www.st.com/resource/en/application_note/an4013-introduction-to-timers-for-stm32-mcus.pdf) presents an overview of the timer peripherals for the STM32 product series.

More information about the STM32Cube Drivers can be found in the drivers' user manual of the STM32 series you are using.

For instance for the STM32C5 series: [HAL documentation](https://dev.st.com/stm32cube-docs/stm32c5xx-hal-drivers/latest/en/index.html).

More information about the STM32 ecosystem can be found in the [STM32 MCU Developer Zone](https://www.st.com/content/st_com/en/stm32-mcu-developer-zone/embedded-software.html).


## __6. License__

Copyright (c) 2026 STMicroelectronics.

This software is licensed under terms that can be found in the LICENSE file in the root directory
of this software component.
If no LICENSE file comes with this software, it is provided AS-IS.
