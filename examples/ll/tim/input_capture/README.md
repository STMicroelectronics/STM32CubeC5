<img src="doc/subbrand-stm32.svg" width="50" alt="STM32 Subbrand Logo"/>

# __Example: *ll_tim_input_capture*__

**Example version:** 2.0.8

[![User Manual](doc/read_the-UM.svg)](https://dev.st.com/stm32cube-docs/examples/arch-v1/en/index.html "An offline version is also available in the STM32Cube firmware package.")

How to configure the TIM peripheral in input capture mode to measure the frequency of an external signal in interrupt mode.


## __1. Detailed scenario__

The external signal is received on a timer's input pin and is routed to a capture/compare register, which measures the period of the signal.

__Initialization phase__: At main program start, the `mx_system_init()` function is called. It initializes the peripherals, nonvolatile memory (such as flash memory, NVM, or external memories), MPU regions (if applicable), the system clock, and the SysTick.

__Step 1__: Initializes the TIM peripheral for input capture measurement.

__Step 2__: Starts the timer channel in input capture mode.

__Step 3__: Computes the frequency by measuring the time between two successive rising edges of the external input signal.

__End of example__: As long as no error occurs, the steps 3 run in an infinite loop.


## __2. Example configuration__

[![Configuration Manual](doc/configure_with-ConfigurationMa.svg)](https://dev.st.com/stm32cube-docs/examples/arch-v1/en/configure/config_toc.html "An offline version is also available in the STM32Cube firmware package.")

### __2.1. Timer configuration:__

This example demonstrates the following peripherals:

__TIM__:

The timer is configured in input capture mode with a single channel mapped to a GPIO for input capture.

The capture compare register is configured to trigger on the rising edge, capturing the current timer counter value without resetting it.

The maximum period value is set respectively to 0xFFFF or 0xFFFFFFFF for 16bits or 32bits timers.

The timer's internal input clock (tim_ker_ck) is derived from the system clock. The exact relation depends on the STM32 series.

The timer's counter clock (tim_cnt_ck) is obtained by dividing tim_ker_ck with the timer prescaler:

> tim_cnt_ck = tim_ker_ck / (TIMx_PSC + 1)

The application reads both tim_ker_ck (from the clock tree configuration) and the timer prescaler (from the TIMx_PSC register) at runtime.
So, the frequency computation remains correct when the clock tree or the timer prescaler is changed in STM32CubeMX2.


__GPIO__:

We configure the GPIO pin as a timer channel pin, thanks to the appropriate alternate function.

### __2.2. Input Signal frequency configuration:__

__Measurement principle__:

The purpose of the input capture configuration is to analyze an incoming signal frequency.

<details>
<summary>Input Capture Analysis Mode</summary>

  The timer's input channel receives the external signal through the associated GPIO.

  To measure the frequency of the input signal, we need to measure the time between two rising edges.
  When a rising edge is detected, the timer counter value (TIM_CNT) is saved into the capture compare register.

  When the first rising edge occurs, the counter value is recorded. Another counter value is recorded after the second rising edge occurs. The difference between these two counter values is then calculated. This difference is the signal period expressed in timer's counter clock cycles, which gives us the frequency.

  The interrupt callback function is called whenever a rising edge is detected. When called the first time, `capture_idx` is 0, so `ic_value1` will be recorded. When called after the second rising edge, `capture_idx` is 1, so `ic_value2` will be recorded. We will then calculate the difference between the two input capture values.

  In the timing diagram below, the first rising edge captures TIMx_CNT = 0003 and the second rising edge captures TIMx_CNT = 0008. The signal period is diff_Capture = 0008 - 0003 = 5 timer's counter clock cycles.

  The timer's internal input clock (tim_ker_ck) is calculated based on the setup we have done for our timer. The frequency is equal to the reference clock divided by the difference. This is because the counter value depends on the timer clock.

  The measurements are made in number of the timer's counter clock cycles:

  - CCRx stores the current timer counter value. The callback function calculates the difference between two stored values to determine the period of the signal

  This gives the following mathematical relations:

    Signal's period in seconds = period of the timer's counter in seconds * diff_Capture
    Signal's frequency in Hz = 1 / (period of the timer's counter in seconds * diff_Capture)

  And the frequency of the timer's counter in Hz is the timer's counter clock. So, this gives:

    Signal's frequency in Hz = timer's counter clock in Hz / diff_Capture

  ![input_capture_mode_timing](doc/input_capture_mode_timing.svg)

</details>

 __Measurement precision__:

The timer clock is limiting the measurable input frequency and measurement accuracy.

<details>
<summary>Input Capture Precision</summary>
  The measured frequency precision depends on the timer settings.
  The timer counts in number of counter's clock cycles (values stored in CCRx).
  The clock and the signal edge might not be perfectly aligned, leading to a potential counting error of +/- 1.

  The measurement precision is the ratio of the timer's counter clock frequency (tim_cnt_ck) to the frequency of the signal (F_m).

    precision = tim_cnt_ck / F_m

  The precision cannot exceed the resolution provided by the timer's clock frequency.
  For a measured frequency of F_m Hz, the precision in % is 100 / CCRx.

  For example, for an external PWM signal with a frequency of 40 MHz and the tim_cnt_ck set to 80 MHz:

  - The period of the PWM signal is 25 ns.
  - The period of the tim_cnt_ck is 12.5 ns.

  The period of the signal represents two timer's counter clock cycles (CCRx=2).
  This gives a precision of 50%.

  To achieve a precision p, the value of CCRx must be greater than 100 / p.

  For instance, to reach a high precision of 5%, CCRx must be greater than 100 / 5 = 20.

  To obtain this precision, the timer's counter clock frequency must be at least 20 times higher than the frequency of the external signal being measured.

  > **_CONCLUSION_**: By ensuring that the timer's clock frequency is much higher than the frequency of the signal, you can minimize the impact of the +/- 1 count uncertainty.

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

<details>
<summary>Asynchronous Input Capture Interrupt Processing</summary>

In the context of input capture, "asynchronous" means that the input capture interrupt can occur independently of the main program flow. This ensures that the input capture is handled immediately and accurately, regardless of what the main program is doing.

This asynchronous processing allows the system to respond to external events in real-time, ensuring precise measurement of signal characteristics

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

  Timer's counter clock configuration:

    - The timer's internal input clock (tim_ker_ck) is the AHB clock (HCLK).
    - HCLK depends on the system clock (sys_clk) according to this formula:
      HCLK = sys_clk / HPRE
      With HPRE the AHB prescaler.

      So, tim_ker_ck = HCLK = sys_clk / HPRE in Hz

  To obtain the timer's counter clock frequency (tim_cnt_ck), the timer prescaler register (TIM_PSC) is computed as follows:

      TIM_PSC = ( (sys_clk / HPRE) / tim_cnt_ck ) - 1

Standard STM32C5xx timer clock distribution diagram:
    <!--
@startuml
@startditaa{doc/stm32c5_peripherals_clocks.png}

               +---------------+
  sys_clk      |     HPRE      |      tim_ker_ck (HCLK)
------------+->+ / 1,2,...,512 +-----------------+->
               +---------------+       To TIMx

@endditaa
@enduml
-->
  ![clocks](doc/stm32c5_peripherals_clocks.png)

In this configuration:

  - The sys_clk is set to 144 MHz.
  - The AHB prescaler (HPRE) is set to 1, so tim_ker_ck = HCLK = 144 MHz.
  - The timer counter clock is set to 1 MHz.

To obtain a timer counter clock at 1 MHz with the tim_ker_ck set to 144 MHz, the timer prescaler must be:

      timer_prescaler = (HCLK / 1 MHz) - 1

  </details>

  <details>
    <summary>On board NUCLEO-C542RC.</summary>

  |  MCU pin  |  Signal name  |  User Label   |
  |:---------:|:-------------:|:-------------:|
  |    PH0    |  RCC_OSC_IN   |       -       |
  |    PH1    |  RCC_OSC_OUT  |       -       |
  |    PA8    |   TIM1_CH1    |       -       |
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
  |    PA8    |   TIM1_CH1    |       -       |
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
  |    PA8    |   TIM1_CH1    |       -       |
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
  |    PA8    |   TIM1_CH1    |       -       |
  |    PA5    |     GPIO      | MX_STATUS_LED |

  For this board, HCLK is 200 MHz, leading to get:

    timer_prescaler = (200 MHz / 1 MHz) - 1 = 199

  </details>

  <details>
    <summary>On board NUCLEO-C5Q1ZG.</summary>

  |  MCU pin  |  Signal name  |  User Label   |
  |:---------:|:-------------:|:-------------:|
  |    PH0    |  RCC_OSC_IN   |       -       |
  |    PH1    |  RCC_OSC_OUT  |       -       |
  |    PA8    |   TIM1_CH1    |       -       |
  |    PA5    |     GPIO      | MX_STATUS_LED |

  For this board, HCLK is 200 MHz. The timer prescaler is:

    timer_prescaler = (200 MHz / 1 MHz) - 1 = 199

  </details>
</details>

</details>


## __4. Troubleshooting__

[![Troubleshooting](doc/debug_with-Troubleshooting.svg)](https://dev.st.com/stm32cube-docs/examples/arch-v1/en/debug/debug_toc.html "An offline version is also available in the STM32Cube firmware package.")

Here are the points of attention for this specific example:

__System clock__: The timer clock depends on the system clock configuration. The example reads the timer kernel clock and the timer prescaler at runtime, so the computed frequency follows the STM32CubeMX2 configuration. However, changing the CPU clock, the bus clocks, or the timer prescaler changes the timer's counter clock, and therefore the measurement precision and the minimal measurable frequency.


## __5. See Also__

[![SeeAlso](doc/go_further_with-STM32.svg)](https://dev.st.com/stm32cube-docs/examples/arch-v1/en/more/more_toc.html "An offline version is also available in the STM32Cube firmware package.")

You can also refer to these other examples:

- ll_tim_pwm_output: demonstrates how to use the TIM peripheral to generate a PWM signal.

- hal_tim_input_capture: demonstrates the same input capture frequency measurement with the HAL API.

This [General-purpose timer cookbook for STM32 microcontrollers (ref. AN4776)](https://www.st.com/resource/en/application_note/an4776-how-to-use-general-purpose-timer-peripheral-on-stm32-mcus.pdf) provides a simple and clear description of the basic features and operating modes of the STM32 general-purpose timer peripherals.

This [STM32 cross-series timer overview (ref. AN4013)](https://www.st.com/resource/en/application_note/an4013-introduction-to-timers-for-stm32-mcus.pdf) presents an overview of the timer peripherals for the STM32 product series.

More information about the STM32Cube Drivers can be found in the drivers' user manual of the STM32 series you are using.

More information about the STM32 ecosystem can be found in the [STM32 MCU Developer Zone](https://www.st.com/content/st_com/en/stm32-mcu-developer-zone/embedded-software.html).


## __6. License__

Copyright (c) 2025 STMicroelectronics.

This software is licensed under terms that can be found in the LICENSE file in the root directory
of this software component.
If no LICENSE file comes with this software, it is provided AS-IS.
