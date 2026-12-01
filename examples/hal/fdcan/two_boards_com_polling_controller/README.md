<img src="doc/subbrand-stm32.svg" width="50" alt="STM32 Subbrand Logo"/>

# __Example: *hal_fdcan_two_boards_com_polling_controller*__

**Example version:** 2.0.8

[![User Manual](doc/read_the-UM.svg)](https://dev.st.com/stm32cube-docs/examples/arch-v1/en/index.html "An offline version is also available in the STM32Cube firmware package.")

How to handle an infinite number of transmit-receive transactions between two boards based on the FDCAN-bus protocol with the HAL API, in polling mode.


## __1. Detailed scenario__

__Initialization phase__: At main program start, the `mx_system_init()` function is called. It initializes the peripherals, nonvolatile memory (such as flash memory, NVM, or external memories), MPU regions (if applicable), the system clock, and the SysTick.

The application executes the following __example steps__:

__Step 1__: configures and initializes the FDCAN instance.

__Step 2__: starts the communication by sending a message to the responder in blocking mode, within a specific timeout period. A counter of attempts is reset when initiating the communication loop.

__Step 3__: expects to receive the filtered message back within the specified timeout period, in blocking mode.

__Step 4__: checks that the sent and received messages match (ID, DLC, and data fields) and continues to __Step2__ if no error occurs.

If the data transmit or receive operation fails or the exchanged buffers are different, the controller restarts the communication by sending again the same message. The error_handler() function is called when the maximum number of attempts is reached.

__End of example__: If no error occurs, the data is transferred indefinitely between the controller and the responder. If the maximum number of attempts is reached, the data transfer is stopped and an error status is reported.

If you enable **`USE_TRACE`**, you can follow these steps, in the nominal case of execution, in the terminal logs:

```text
[INFO] Step 1: Device initialization COMPLETED.
[INFO] Controller - Tx/Rx Buffers IDENTICAL. Transfer COMPLETED of 8 bytes.
[INFO] Controller - Tx/Rx Buffers IDENTICAL. Transfer COMPLETED of 8 bytes.
[INFO] Controller - Tx/Rx Buffers IDENTICAL. Transfer COMPLETED of 8 bytes.
```

The following **message sequence chart** is used to describe the FDCAN communication behavior between the controller board and the responder board.

![fdcan-two-boards-com-polling_NominalCase](doc/fdcan-two-boards-com-polling_NominalCase.svg)

<details>
<summary> Expand this tab to visualize the sequence chart diagram in case of a data transmission error.</summary>

![fdcan-two-boards-com-polling_RetryMechanism-TxError](doc/fdcan-two-boards-com-polling_RetryMechanism-TxError.svg)
</details>

<details>
<summary> Expand this tab to visualize the sequence chart diagram in case of a data reception error.</summary>

![fdcan-two-boards-com-polling_RetryMechanism-RxError](doc/fdcan-two-boards-com-polling_RetryMechanism-RxError.svg)
</details>


## __2. Example configuration__

[![Configuration Manual](doc/configure_with-ConfigurationMa.svg)](https://dev.st.com/stm32cube-docs/examples/arch-v1/en/configure/config_toc.html "An offline version is also available in the STM32Cube firmware package.")

This example demonstrates the **FDCAN peripheral** configured as indicated below:

- The FDCAN standard (11 bits) frame format is selected.
- The FDCAN IP is configured to run at a 500kbds speed for nominal phase (sampling point at 75%) and 2Mbds for data phase (sampling point at 80%).
- The FDCAN-bus timings are directly calculated by STM32CubeMX by referring to the FDCAN initialization section in the reference manual.
- The selected GPIO pins support the FDCAN alternate function. They are configured in push pull mode.
- The FDCAN IP is configured to use only one filter.


## __3. Hardware environment and setup__

### __3.1. Generic Setup__

This section describes the hardware setup principles that apply to any board.

The FDCAN bus works with two dedicated lines (CAN_H and CAN_L) at specific voltage level. So, a CAN/FDCAN transceiver is needed to interface FDCAN_TX and FDCAN_RX pins to a real FDCAN bus.

<!--
@startditaa{doc/example_hal_fdcan_two_boards_com_polling_controller-setup.png} -E -S
    /-------------------------\                                                /-------------------------\
    |          /--------------+       FDCAN                        FDCAN       +--------------\          |
    |          | STM32 FDCAN  |    Transceiver                   Transceiver   |  STM32 FDCAN |          |
    |          |              |     /------\                      /------\     |              |          |
    |          |              |     |      |        CAN_L         |      |     |              |          |
    |          |   FDCAN_TX --+-----+      +----------------------+      +-----+-- FDCAN_TX   |          |
    |          |              |     |      |                      |      |     |              |          |
    |          |   FDCAN_RX --+-----+      +----------------------+      +-----+-- FDCAN_RX   |          |
    |          |         c4BE |     |      |        CAN_H         |      |     |       c4BE   |          |
    |          \--------------+     |      |                      |      |     +--------------/          |
    |                     GND +-----+      |                      |      +-----+ GND                     |
    |        STM32 MCU on     |     \------/                      \------/     |     STM32 MCU on        |
    |       Controller board  |                                                |     Responder board     |
    \-------------------------/                                                \-------------------------/
@endditaa
-->

![example_hal_fdcan_two_boards_com_polling_controller-setup](doc/example_hal_fdcan_two_boards_com_polling_controller-setup.png)

### __3.2. Specific board setups__

This section describes the exact hardware configurations of your project.

The FDCAN lines can be observed by connecting an oscilloscope or a logic analyzer to the corresponding board connectors.

On several ST boards, an FDCAN transceiver is already present.

If not, you can use an external FDCAN transceiver like [MIKROE - MCP2542 CLICK](https://www.mikroe.com/mcp2542-click).

To connect the module, please follow these wiring indications:

- Connect GND, 5V and 3V3 on the MCP2545 CLICK board.
- Connect MCP2545 CLICK TX pin to FDCAN RX pin.
- Connect MCP2545 CLICK RX pin to FDCAN TX pin.

<!-- YOUR BOARDS ADDED HERE BY README GENERATION -->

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
  |    PB8    |   FDCAN1_RX   |       -       |
  |    PB9    |   FDCAN1_TX   |       -       |

  An FDCAN transceiver is present on this board, FDCAN signals are available on a dedicated connector.

  </details>

  <details>
    <summary>On board NUCLEO-C562RE.</summary>

  |  MCU pin  |  Signal name  |  User Label   |
  |:---------:|:-------------:|:-------------:|
  |    PA5    |     GPIO      | MX_STATUS_LED |
  |    PH0    |  RCC_OSC_IN   |       -       |
  |    PH1    |  RCC_OSC_OUT  |       -       |
  |    PA2    |   USART2_TX   |       -       |
  |    PB8    |   FDCAN1_RX   |       -       |
  |    PB9    |   FDCAN1_TX   |       -       |

  An FDCAN transceiver is present on this board, FDCAN signals are available on a dedicated connector.

  </details>

  <details>
    <summary>On board NUCLEO-C5K1RC.</summary>

  |  MCU pin  |  Signal name  |  User Label   |
  |:---------:|:-------------:|:-------------:|
  |    PA5    |     GPIO      | MX_STATUS_LED |
  |    PH0    |  RCC_OSC_IN   |       -       |
  |    PH1    |  RCC_OSC_OUT  |       -       |
  |    PA2    |   USART2_TX   |       -       |
  |    PB8    |   FDCAN1_RX   |       -       |
  |    PB9    |   FDCAN1_TX   |       -       |

  An FDCAN transceiver is present on this board, FDCAN signals are available on a dedicated connector.

  </details>

  <details>
    <summary>On board NUCLEO-C5Q1ZG.</summary>

  |  MCU pin  |  Signal name  |  User Label   |
  |:---------:|:-------------:|:-------------:|
  |    PA5    |     GPIO      | MX_STATUS_LED |
  |    PH0    |  RCC_OSC_IN   |       -       |
  |    PH1    |  RCC_OSC_OUT  |       -       |
  |    PA2    |   USART2_TX   |       -       |
  |    PB8    |   FDCAN1_RX   |       -       |
  |    PB9    |   FDCAN1_TX   |       -       |

  An FDCAN transceiver is present on this board, FDCAN signals are available on a dedicated connector.

  </details>
</details>







## __4. Troubleshooting__

[![Troubleshooting](doc/debug_with-Troubleshooting.svg)](https://dev.st.com/stm32cube-docs/examples/arch-v1/en/debug/debug_toc.html "An offline version is also available in the STM32Cube firmware package.")

Here are the points of attention for this specific example:

The filters configuration must be done before starting the FDCAN peripheral.

As FDCAN frame length can be variable, you must prepare an Rx buffer with the maximum expected size (64 for FDCAN - 8 for CAN). You can get the size of any received frame thanks to its hal_fdcan_rx_fifo_header_t element.


## __5. See Also__

[![SeeAlso](doc/go_further_with-STM32.svg)](https://dev.st.com/stm32cube-docs/examples/arch-v1/en/more/more_toc.html "An offline version is also available in the STM32Cube firmware package.")

This [application note](https://www.st.com/resource/en/application_note/an5348-introduction-to-fdcan-peripherals-for-stm32-mcus.pdf)
explains in details CAN IP features and its applications.

This [application note](https://www.st.com/resource/en/product_training/STM32G4-Peripheral-Flexible_Datarate_Controller_Area_Network_FDCAN.pdf)
shows FDCAN additional features towards classical CAN protocol.

The documentation of the drivers of the relevant STM32 series contains more detailed information.

For instance for the STM32C5 series: [HAL documentation](https://dev.st.com/stm32cube-docs/stm32c5xx-hal-drivers/latest/en/index.html).

More information about the STM32 ecosystem can be found in the [STM32 MCU Developer Zone](https://www.st.com/content/st_com/en/stm32-mcu-developer-zone/embedded-software.html).


## __6. License__

Copyright (c) 2026 STMicroelectronics.

This software is licensed under terms that can be found in the LICENSE file in the root directory
of this software component.
If no LICENSE file comes with this software, it is provided AS-IS.
