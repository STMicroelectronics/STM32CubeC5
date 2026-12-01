<img src="doc/subbrand-stm32.svg" width="50" alt="STM32 Subbrand Logo"/>

# __Example: *hal_i3c_sensor_private_it_controller*__

**Example version:** 2.0.5

[![User Manual](doc/read_the-UM.svg)](https://dev.st.com/stm32cube-docs/examples/arch-v1/en/index.html "An offline version is also available in the STM32Cube firmware package.")

How to handle as Controller data buffer transmission/reception between a board and the sensor LSM6DSV16X present on X-NUCLEO-IKS01A3, in private mode with the HAL API, using interrupt (IT) mode.


## __1. Detailed scenario__

__Initialization phase__: At main program start, the `mx_system_init()` function is called. It initializes the peripherals, nonvolatile memory (such as flash memory, NVM, or external memories), MPU regions (if applicable), the system clock, and the SysTick.

The application executes the following __example steps__:

__Step 1__: The I3C peripheral is initially configured at 1 MHz as LSM6DSV16X start at reset, with user callbacks registered for controller events.

__Step 2__: The controller performs the one-time target address assignment and sensor configuration sequence by preparing the transfer context and sending the broadcast CCC commands.

__Step 3__: The controller completes the sensor setup by sending the direct `SETDASA` CCC, reconfiguring the I3C bus to 12.5 MHz, and transmitting the sensor configuration buffer.

__Step 4__: The controller repeatedly performs private write/read transfers to exchange data with the sensor, retrieves temperature, gyroscope, and accelerometer values, and displays them on the STLink console.
The sequence then returns to Step 4 indefinitely if no error occurs.

__End of example__: This example runs endlessly, with the controller repeatedly acquiring and processing sensor data without a defined exit point.
You can verify that the example runs properly via the status LED and the `ExecStatus` variable.

If you enable `USE_TRACE`, you can follow these execution steps in the terminal logs:

```text
[INFO] Step1: I3C initialized.
[INFO] Step2: CCC Broadcast command sent.
[INFO] Step3: Sensor is configured.
[INFO] -------------------LSM6DSO Measurement------------------
[INFO]  Temperature (Celsius degree): 24
[INFO]  GYR_X: -156, GYR_Y: 83, GYR_Z: 92
[INFO]  ACC_X: 537 , ACC_Y: 326, ACC_Z: 16488
```


## __2. Example configuration__

[![Configuration Manual](doc/configure_with-ConfigurationMa.svg)](https://dev.st.com/stm32cube-docs/examples/arch-v1/en/configure/config_toc.html "An offline version is also available in the STM32Cube firmware package.")

This example demonstrates the following peripherals.

__I3C__: is configured as indicated below:

- The target address is set to 0x32U. It can be configured by changing the value of the DEVICE_TARGET_ADDR variable.

- The bus usage, including the I3C bus and its duty cycle timings, is calculated by STM32CubeMX2 in accordance with the I3C initialization section of the reference manual.

- While sensor initialization start in I2C mode, the bus is configured as an `I3C pure bus`.

- Set the Rx FIFO threshold to `4 bytes`.

- The event and error interrupts of the I3C instance are configured and enabled in the NVIC.


## __3. Hardware environment and setup__

### __3.1. Generic Setup__

- Plug a X-NUCLEO-IKS4A1 ([X-NUCLEO-IKS4A1](https://www.st.com/en/evaluation-tools/x-nucleo-iks4a1.html)) expansion board on arduino connector.

<!--
@startuml
@startditaa{doc/example_hal_i3c_sensor_private_it_controller-setup.png} 
+-----------------------+     +-----------------------+
|  /--------------------+     +--------------------\  |
|  | STM32 MCU          |     |  LSM6DSV16X        |  |
|  | (Controller Board) |     |(Sensor on X- NUCLEO|  |
|  |                    |     |   -IKS4A1 Board)   |  |
|  |           c4BE     |     | c4BE               |  |
|  |                    |     |                    |  |
|  |                    |     |                    |  |
|  |                    |     |                    |  |
|  |I3C1_SCL  o---------+-----+---- SCL            |  |
|  |                    |     |                    |  |
|  |I3C1_SDA  o---------+-----+---- SDA            |  |
|  |                    |     |                    |  |
|  |   GND    o---------+-----+----  GND           |  |
|  \--------------------+     +--------------------/  |
|                       |     |                       |
|                       |     |                       |
+-----------------------+     +-----------------------+
@endditaa
@enduml
-->

![example_hal_i3c_sensor_private_it_controller-setup-setup](doc/example_hal_i3c_sensor_private_it_controller-setup.png)

### __3.2. Specific board setups__

The I3C serial clock (SCL) and data (SDA) lines can be observed by connecting an oscilloscope or a logic analyzer to the corresponding board connectors.

This section describes the exact hardware configurations of your project.

<details>
  <summary>On STM32C5 series.</summary>
  <details>
    <summary>I3C speed</summary>

  The speed configured for these series is 5MHz .

  </details>

  <details>
    <summary>On board NUCLEO-C542RC.</summary>

  |  MCU pin  |  Signal name  |  User Label   |
  |:---------:|:-------------:|:-------------:|
  |    PA5    |     GPIO      | MX_STATUS_LED |
  |    PH0    |  RCC_OSC_IN   |       -       |
  |    PH1    |  RCC_OSC_OUT  |       -       |
  |    PA2    |   USART2_TX   |       -       |
  |    PB6    |   I3C1_SCL    |       -       |
  |    PB7    |   I3C1_SDA    |       -       |

  </details>

  <details>
    <summary>On board NUCLEO-C562RE.</summary>

  |  MCU pin  |  Signal name  |  User Label   |
  |:---------:|:-------------:|:-------------:|
  |    PA5    |     GPIO      | MX_STATUS_LED |
  |    PH0    |  RCC_OSC_IN   |       -       |
  |    PH1    |  RCC_OSC_OUT  |       -       |
  |    PA2    |   USART2_TX   |       -       |
  |    PB6    |   I3C1_SCL    |       -       |
  |    PB7    |   I3C1_SDA    |       -       |

  </details>

  <details>
    <summary>On board NUCLEO-C5A3ZG.</summary>

  |  MCU pin  |  Signal name  |  User Label   |
  |:---------:|:-------------:|:-------------:|
  |    PA5    |     GPIO      | MX_STATUS_LED |
  |    PH0    |  RCC_OSC_IN   |       -       |
  |    PH1    |  RCC_OSC_OUT  |       -       |
  |    PA2    |   USART2_TX   |       -       |
  |    PB6    |   I3C1_SCL    |       -       |
  |    PB7    |   I3C1_SDA    |       -       |

  </details>

  <details>
    <summary>On board NUCLEO-C5K1RC.</summary>

  |  MCU pin  |  Signal name  |  User Label   |
  |:---------:|:-------------:|:-------------:|
  |    PA5    |     GPIO      | MX_STATUS_LED |
  |    PH0    |  RCC_OSC_IN   |       -       |
  |    PH1    |  RCC_OSC_OUT  |       -       |
  |    PA2    |   USART2_TX   |       -       |
  |    PB7    |   I3C1_SDA    |       -       |
  |    PB6    |   I3C1_SCL    |       -       |

  </details>

  <details>
    <summary>On board NUCLEO-C5Q1ZG.</summary>

  |  MCU pin  |  Signal name  |  User Label   |
  |:---------:|:-------------:|:-------------:|
  |    PA5    |     GPIO      | MX_STATUS_LED |
  |    PH0    |  RCC_OSC_IN   |       -       |
  |    PH1    |  RCC_OSC_OUT  |       -       |
  |    PA2    |   USART2_TX   |       -       |
  |    PB7    |   I3C1_SDA    |       -       |
  |    PB6    |   I3C1_SCL    |       -       |

  </details>
</details>



## __4. Troubleshooting__

[![Troubleshooting](doc/debug_with-Troubleshooting.svg)](https://dev.st.com/stm32cube-docs/examples/arch-v1/en/debug/debug_toc.html "An offline version is also available in the STM32Cube firmware package.")

Here are the points of attention for this specific example:

  1. Note that the sensor is directly plugged into the Nucleo board via the Arduino-compatible connectors, ensuring a reliable hardware connection.

  2. Ensure that the sensor (target) is configured to handle the exact number of bytes expected from the controller during private command transactions.

  3. Verify that the sensor has received and acknowledged its dynamic address assignment before any private command transactions.

  4. Monitor for not acknowledged or unexpected responses during communication, and implement appropriate error handling or retries as needed.


## __5. See Also__

[![SeeAlso](doc/go_further_with-STM32.svg)](https://dev.st.com/stm32cube-docs/examples/arch-v1/en/more/more_toc.html "An offline version is also available in the STM32Cube firmware package.")

- You can find the application note AN5879 related to the I3C MANUAL on the [AN5879](https://www.st.com/resource/en/application_note/an5879-introduction-to-i3c-for-stm32-mcus.pdf) website if you want to go further on some technical details of the I3C bus

The documentation of the drivers of the relevant STM32 series contains more detailed information.

For instance for the STM32C5 series: [HAL documentation](https://dev.st.com/stm32cube-docs/stm32c5xx-hal-drivers/latest/en/index.html).

More information about the STM32 ecosystem can be found in the [STM32 MCU Developer Zone](https://www.st.com/content/st_com/en/stm32-mcu-developer-zone/embedded-software.html).


## __6. License__

Copyright (c) 2026 STMicroelectronics.

This software is licensed under terms that can be found in the LICENSE file in the root directory
of this software component.
If no LICENSE file comes with this software, it is provided AS-IS.
<img src="doc/subbrand-stm32.svg" width="50" alt="STM32 Subbrand Logo"/>
