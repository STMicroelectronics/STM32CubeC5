<img src="doc/subbrand-stm32.svg" width="50" alt="STM32 Subbrand Logo"/>

# __Example: *hal_adc_trigger_timer_dma*__

**Example version:** 2.0.8

[![User Manual](doc/read_the-UM.svg)](https://dev.st.com/stm32cube-docs/examples/arch-v1/en/index.html "An offline version is also available in the STM32Cube firmware package.")

How to use an ADC peripheral to perform a single ADC conversion on a channel at each trigger event from a timer. Converted data is transferred by DMA.
This example is based on the ADC HAL API.


## __1. Detailed scenario__

__Initialization phase__: At main program start, the `mx_system_init()` function is called. It initializes the peripherals, nonvolatile memory (such as flash memory, NVM, or external memories), MPU regions (if applicable), the system clock, and the SysTick.

The application executes the following __example steps__:

__Step 1__: The ADC is configured to convert a single channel, single conversion mode, from HW trigger: timer peripheral.

__Step 2__: The ADC autocalibration is performed to ensure accurate measurements. The calibration is a prerequisite
to any ADC operation. It removes the systematic errors that may vary from chip to chip.

__Step 3__: The ADC conversion is started in DMA mode. The TIM is started to trigger the ADC conversion to provide a time base of 1kHz.
Every TIM triggers,ADC conversion data is transferred by DMA into the array "AdcRawData".

__Step 4__: Computation of ADC conversions raw data to physical values. Prints the ADC raw value and the ADC computed corresponding voltage.

__End of example__: The ADC conversion is repeated every second endlessly (step 3 and step 4 are running in a loop).
The example status is reported via the variable **`ExecStatus`**, and the status LED
remains turned on in case of success.

If you enable `USE_TRACE`, you can follow these execution steps in the terminal logs:

```test
[INFO] Step 1: ADC initialization COMPLETED.
[INFO] Step 2: ADC start and calibration COMPLETED. TIM start COMPLETED.
[INFO] Step 3: ADC start conversion COMPLETED.
[INFO] Step 4: ADC conversion DONE.  AdcRawData[0] = 0x0  AdcRawData[1] = 0x0  AdcRawData[2] = 0x0
[INFO] Step 4: ADC conversion DONE.  Voltage  AdcMilliVolt[0] = 0 mV AdcMilliVolt[1] = 0 mV  Voltage  AdcMilliVolt[2] = 0 mV
[INFO] Step 3: ADC start conversion COMPLETED.
[INFO] Step 4: ADC conversion DONE.  AdcRawData[0] = 0xfff  AdcRawData[1] = 0xfff  AdcRawData[2] = 0xfff
[INFO] Step 4: ADC conversion DONE.  Voltage  AdcMilliVolt[0] = 3300 mV AdcMilliVolt[1] = 3300 mV  Voltage  AdcMilliVolt[2] = 3300 mV
...
```


## __2. Example configuration__

[![Configuration Manual](doc/configure_with-ConfigurationMa.svg)](https://dev.st.com/stm32cube-docs/examples/arch-v1/en/configure/config_toc.html "An offline version is also available in the STM32Cube firmware package.")

__ADC__: is configured with the following parameters:

- Single channel conversion.
- Trigger Timer:Timer is configured to provide a time base of 1kHz.
- DMA transfer.

__DMA__:

Configured to transfer data from the ADC to memory registers upon ADC request. The data is stored in a buffer with a fixed source address and an incremented destination address.
The buffer containing the ADC conversion values is AdcRawData long (tree values).

__TIM__: Configured to trigger the ADC conversion with the following parameters:

  - Timer update event is used as an output trigger (TRGO).
  - Parameters have been chosen to get a 1kHz signal in the output of the TIM to trigger the ADC.

<details>
<summary>The aim is to provide a time base of 1kHz</summary>
  The time counter clock is set to 64KHz.

  The buffer that contains the adc  converted values is BUFFER_LENGTH  (3 values).
  Therefore, each sample of the buffer signal should be converted with a frequency of 1kHz

  *Note:* This frequency corresponds to the timer frequency.

  To get this 1kHz, with a 64KHz timer counter clock:

    ARR = (64 MHz / 1 kHz) - 1 = 63

  *Note:* The "+1" used in the formulas is needed because the registers' values start from 0.
</details>


## __3. Hardware environment and setup__

### __3.1. Generic Setup__

JTAG/SWD probe may be used to check variables.

### __3.2. Specific board setups__

This section describes the exact hardware configurations of your project.
This example can run without external setup: in this case, ADC measures a floating voltage level and
conversion data are not deterministic.
To control voltage converted by ADC, apply a voltage level in range [0; VDDA] on pin ADCx_INy mentioned in table below.

<details>
  <summary>On STM32C5 series.</summary>
  <details>
    <summary>Common configuration.</summary>

  Timer's counter clock configuration with prescalers set to 1:
    - The timer's internal input clock (tim_ker_ck) is set to the system clock (SYSCLK).
      tim_ker_ck = SYSCLK (system clock)
  To obtain the timer's counter clock frequency (tim_cnt_ck), the timer prescaler register (TIM_PSC) is computed as follows:
      TIM_PSC = (SYSCLK / tim_cnt_ck ) - 1
  In this configuration:

    - The timer counter clock is set to 64kHz.

For each board, use its configured HCLK to calculate the timer prescaler:

      timer_prescaler = (HCLK / 64 kHz) - 1

  </details>

  <details>
    <summary>On board NUCLEO-C562RE.</summary>

  |  MCU pin  |  Signal name  |  User Label   |
  |:---------:|:-------------:|:-------------:|
  |    PA5    |     GPIO      | MX_STATUS_LED |
  |    PH0    |  RCC_OSC_IN   |       -       |
  |    PH1    |  RCC_OSC_OUT  |       -       |
  |    PA2    |   USART2_TX   |       -       |
  |    PA4    |   ADC1_IN4    |       -       |

  The example uses ADC1 on channel ADC1_IN4.

  For this board, HCLK is 144 MHz. The timer prescaler is:

      timer_prescaler = (144 MHz / 64 kHz) - 1 = 2249

  </details>

  <details>
    <summary>On board NUCLEO-C5K1RC.</summary>

  |  MCU pin  |  Signal name  |  User Label   |
  |:---------:|:-------------:|:-------------:|
  |    PA5    |     GPIO      | MX_STATUS_LED |
  |    PH0    |  RCC_OSC_IN   |       -       |
  |    PH1    |  RCC_OSC_OUT  |       -       |
  |    PA2    |   USART2_TX   |       -       |
  |    PA4    |   ADC1_IN4    |       -       |

  For this board, HCLK is 200 MHz. The timer prescaler is:

      timer_prescaler = (200 MHz / 64 kHz) - 1 = 3124

  </details>

  <details>
    <summary>On board NUCLEO-C5Q1ZG.</summary>

  |  MCU pin  |  Signal name  |  User Label   |
  |:---------:|:-------------:|:-------------:|
  |    PA5    |     GPIO      | MX_STATUS_LED |
  |    PH0    |  RCC_OSC_IN   |       -       |
  |    PH1    |  RCC_OSC_OUT  |       -       |
  |    PA2    |   USART2_TX   |       -       |
  |    PA4    |   ADC1_IN4    |       -       |

  For this board, HCLK is 200 MHz. The timer prescaler is:

      timer_prescaler = (200 MHz / 64 kHz) - 1 = 3124

  </details>
</details>



</details>


## __4. Troubleshooting__

[![Troubleshooting](doc/debug_with-Troubleshooting.svg)](https://dev.st.com/stm32cube-docs/examples/arch-v1/en/debug/debug_toc.html "An offline version is also available in the STM32Cube firmware package.")

Here are the points of attention for this specific example:

1. Take care of data misalignment:
Depending on DMA data width used, source and destination addresses must respect data alignment.
Please refer to the Reference Manual of your MCU.

2. Take care of DMA ports:
  Depending on STM32 series, and DMA instance used (GPDMA/HPDMA/LPDMA) specific DMA ports constraints must be respected.
  For details, refer to the reference manual of your MCU. You can also see the application note in the `__5. See Also` section.

__Warning__: When debugging the ADC, any read to Data Register (DR) clears the End of Conversion flag (EOC).\
For instance, debugging step by step with any register inspection view, might break the HAL/example behavior.

The __ADC conversion precision__ is highly dependent on the sampling time, which should be adjusted according to the input signal characteristics.

__Sampling time__:
      Before starting a conversion, the ADC must establish a direct connection between the voltage source under
      measurement and the embedded sampling capacitor of the ADC. This sampling time must be long enough for the input
      voltage source to charge the embedded capacitor to the input voltage level.

    ```


## __5. See Also__

[![SeeAlso](doc/go_further_with-STM32.svg)](https://dev.st.com/stm32cube-docs/examples/arch-v1/en/more/more_toc.html "An offline version is also available in the STM32Cube firmware package.")

- [Application Note AN2834](https://www.st.com/resource/en/application_note/AN2834-How-to-optimize-the-ADC-accuracy-in-the-STM32-MCUs.pdf): How to get the best ADC accuracy in STM32 microcontrollers

- [Application Note AN3116](https://www.st.com/resource/en/application_note/AN3116-STM32s-ADC-modes-and-their-applications.pdf): STM32's ADC modes and their applications

- [Application Note AN4195](https://www.st.com/resource/en/application_note/AN4195-stm32f30x-adc-modes-and-application.pdf): STM32F30x ADC modes and application

- [Application Note AN5346](https://www.st.com/resource/en/application_note/AN5346-stm32g4-adc-use-tips-and-recommendations.pdf): STM32G4 ADC use tips and recommendations

- [Application Note AN2668](https://www.st.com/resource/en/application_note/AN2668-Improving-STM32F1-Series-STM32F3-Series-and-STM32Lx-Series-ADC-resolution-by-oversampling.pdf): Improving STM32F1 series, STM32F3 series and STM32Lx series
 ADC resolution by oversampling

- [Application Note AN4073](https://www.st.com/resource/en/application_note/AN4073-How-to-improve-ADC-accuracy-when-using-STM32F2xx-and-STM32F4xx-microcontrollers.pdf): How to improve ADC accuracy when using STM32F2xx and STM32F4xx microcontrollers

- [Application Note AN4629](https://www.st.com/resource/en/application_note/AN4629-ADC-hardware-oversampling-for-microcontrollers-of-the-STM32-L0-and-L4-series.pdf): ADC hardware oversampling for microcontrollers of the STM32L0 and L4 series


- [Application Note AN5354](https://www.st.com/resource/en/application_note/AN5354-Getting-started-with-16-bit-ADC-on-STM32H7-MCUs.pdf): Getting started with the STM32H7 series MCU 16-bit ADC

- [Application Note AN5593](https://www.st.com/resource/en/application_note/AN5593-how-to-use-the-gpdma-for-stm32-mcus.pdf) to get further explanation about DMA port allocation.

- [Training](https://www.st.com/content/ccc/resource/training/technical/product_training/1e/0f/65/34/7e/b0/4e/ca/STM32L4_Analog_ADC.pdf/files/STM32L4_Analog_ADC.pdf/jcr:content/translations/en.STM32L4_Analog_ADC.pdf): STM32L4-Analog-ADC(ADC)

- [Training](https://www.st.com/content/ccc/resource/training/technical/product_training/group0/0b/e4/af/01/4a/92/44/dc/STM32F7_Analog_ADC/files/STM32F7_Analog_ADC.pdf/jcr:content/translations/en.STM32F7_Analog_ADC.pdf): STM32F7_Analog_ADC

The documentation of the drivers of the relevant STM32 series contains more detailed information.

For instance for the STM32C5 series: [HAL documentation](https://dev.st.com/stm32cube-docs/stm32c5xx-hal-drivers/latest/en/index.html).

More information about the STM32 ecosystem can be found in the [STM32 MCU Developer Zone](https://www.st.com/content/st_com/en/stm32-mcu-developer-zone/embedded-software.html).


## __6. License__

Copyright (c) 2026 STMicroelectronics.

This software is licensed under terms that can be found in the LICENSE file in the root directory
of this software component.
If no LICENSE file comes with this software, it is provided AS-IS.
