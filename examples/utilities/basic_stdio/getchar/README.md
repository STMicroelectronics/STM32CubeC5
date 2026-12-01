<img src="doc/subbrand-stm32.svg" width="50" alt="STM32 Subbrand Logo"/>

# __Example: *basic_stdio_getchar*__

**Example version:** 2.0.0

[![User Manual](doc/read_the-UM.svg)](https://dev.st.com/stm32cube-docs/examples/arch-v1/en/index.html "An offline version is also available in the STM32Cube firmware package.")

How to receive one character from a UART with the Basic stdio utility and display the received character with the C standard input/output functions.


## __1. Detailed scenario__

__Initialization phase__: At main program start, the `mx_system_init()` function initializes the system, clocks, GPIOs, UART, and SysTick. The `app_init()` function then initializes Basic stdio on the generated UART.

The application executes the following __example steps__:

__Step 1__: The application initializes Basic stdio and returns `EXEC_STATUS_INIT_OK` when initialization succeeds.

__Step 2__: The application displays `Type a character:` and waits for one character on the UART by calling `getchar()`. The call is blocking: it returns only once a character is received.

__Step 3__: The application displays the decimal code of the received character as `received: <code>`.

__Step 4__: The application returns `EXEC_STATUS_OK`, the main loop turns the status LED on, and the next input cycle starts. Steps 2 to 4 are repeated indefinitely.

__End of example__: This example has no end condition. Steps 2 to 4 are repeated indefinitely.

You can verify that the example runs properly via the status LED and the `ExecStatus` variable:

- Before the first character is received, the status LED is off and `ExecStatus` is `EXEC_STATUS_INIT_OK`.
- After each character is processed, the status LED is on and `ExecStatus` is `EXEC_STATUS_OK`.
- If an error occurs, the status LED flashes (50 ms on, 2 s off) and `ExecStatus` is `EXEC_STATUS_ERROR`.

The terminal interaction is similar to:

```text
Type a character:
g
received: g
Type a character:
```


## __2. Example configuration__

[![Configuration Manual](doc/configure_with-ConfigurationMa.svg)](https://dev.st.com/stm32cube-docs/examples/arch-v1/en/configure/config_toc.html "An offline version is also available in the STM32Cube firmware package.")

### __2.1. Basic stdio configuration__

This example demonstrates the Basic stdio utility configured on a UART:

- UART instance: __HW dependent__
- Direction: transmit and receive (`TX_RX`)
- Baud rate: 115200 bauds
- Data format: 8 data bits, no parity, 1 stop bit (8N1)

The application uses `printf()` to display the prompt and received character, and `getchar()` to read the character from standard input.


## __3. Hardware environment and setup__

### __3.1. Generic Setup__

Connect the board to a computer through the ST-LINK USB connection. Open the ST-LINK virtual COM port in a terminal configured as follows:

<!--
@startuml
@startditaa{doc/ASCII_Board_PC.png}
	+----------------------+       USB        +----------------------------+
	|                      |<---------------->|                            |
	|      Computer        |                  | ST-LINK virtual COM port   |
	|      terminal        |                  |                            |
	+----------------------+                  +-------------+--------------+
                                                          |
                                                          | USARTi
                                                          |
                         +--------------------------------+----------------+
                         | Board                          |                |
                         |                                |                |
                         | USARTi_TX -------------------->| RX             |
                         | USARTi_RX <--------------------| TX             |
                         |                                |                |
                         +--------------------------------+----------------+
@endditaa
@enduml
-->

![hardware setup](doc/ASCII_Board_PC.png)

- Baud rate: 115200
- Data bits: 8
- Parity: None
- Stop bits: 1
- Flow control: None

After programming and resetting the board, enter a character. The application
displays the character it received and waits for the next one.

### __3.2. Specific board setups__

This section describes the exact hardware configurations of your project.

<details>
  <summary>On STM32C5 series.</summary>
  <details>
    <summary>On board NUCLEO-C562RE.</summary>

  |  MCU pin  |  Signal name  |  User Label   |
  |:---------:|:-------------:|:-------------:|
  |    PA5    |     GPIO      | MX_STATUS_LED |
  |    PH0    |  RCC_OSC_IN   |       -       |
  |    PH1    |  RCC_OSC_OUT  |       -       |
  |    PA2    |   USART2_TX   |       -       |
  |    PA3    |   USART2_RX   |       -       |

  </details>
</details>


## __4. Troubleshooting__

[![Troubleshooting](doc/debug_with-Troubleshooting.svg)](https://dev.st.com/stm32cube-docs/examples/arch-v1/en/debug/debug_toc.html "An offline version is also available in the STM32Cube firmware package.")

- If no prompt is displayed, check that the selected COM port is the ST-LINK
    virtual COM port and that the terminal settings are 115200 8N1.
- If the character is not echoed, check the UART RX connection and ensure that
    terminal flow control is disabled.
- If the status LED stays off after a character is entered, the application
    is still blocked in `getchar()`: check the UART RX connection.


## __5. See Also__

[![SeeAlso](doc/go_further_with-STM32.svg)](https://dev.st.com/stm32cube-docs/examples/arch-v1/en/more/more_toc.html "An offline version is also available in the STM32Cube firmware package.")

The Basic stdio utility documentation explains how standard input and output
are redirected to the configured communication peripheral.

The [STM32C5 HAL documentation](https://dev.st.com/stm32cube-docs/stm32c5xx-hal-drivers/latest/en/index.html)
contains more information about UART configuration.

- [STM32Cube documentation](https://dev.st.com/stm32cube-docs/examples/arch-v1/en/index.html)
- [STM32 MCU Developer Zone](https://www.st.com/content/st_com/en/stm32-mcu-developer-zone/embedded-software.html)


## __6. License__

Copyright (c) 2026 STMicroelectronics.

This software is licensed under terms that can be found in the LICENSE file in the root directory
of this software component.
If no LICENSE file comes with this software, it is provided AS-IS.
