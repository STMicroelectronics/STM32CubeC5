<img src="doc/subbrand-stm32.svg" width="50" alt="STM32 Subbrand Logo"/>

# __Example: *lwip_tcp_echo_server_no_os*__

**Example version:** 2.0.0

[![User Manual](doc/read_the-UM.svg)](https://dev.st.com/stm32cube-docs/examples/arch-v1/en/index.html "An offline version is also available in the STM32Cube firmware package.")

How to run a TCP echo server application using the LwIP raw API in bare-metal No_OS mode.

The server listens for incoming TCP connections on a configured port and echoes received data to one client at a time.


## __1. Detailed scenario__

__Initialization phase__: At main program start, the `mx_system_init()` function initializes the target peripherals, clock, and system services. The application initializes LwIP, registers the Ethernet network interface, starts DHCP, and starts the raw TCP echo listener after IPv4 address availability.

The application executes the following __example steps__:

__Step 1__: Initializes the No_OS LwIP stack and starts DHCP.

__Step 2__: Services Ethernet events and LwIP timeouts in the application main loop.

__Step 3__: Waits for DHCP IPv4 assignment, then starts the TCP echo server.

__Step 4__: Accepts one TCP client connection on `APP_TCP_ECHO_SERVER_PORT`.

__Step 5__: Echoes received TCP data through raw API callbacks.

__Step 6__: Closes the connection after the client disconnects and accepts a later connection.

__End of example__: The application runs indefinitely and continues to service the Ethernet interface, LwIP timeouts, and TCP connections.

The No_OS main loop repeatedly calls the Ethernet interface service function and `sys_check_timeouts()`. Ethernet interrupt handling only records pending events; LwIP packet processing and raw TCP callbacks execute in the main context. If DHCP does not provide an address before `APP_LWIP_DHCP_TIMEOUT_MS`, the application applies the manual IPv4 fallback from `application/app_config.h`.

### __1.1 No_OS indications and limitations__

`NO_SYS=1` makes this a single-owner-context application. The example uses only the callback-style raw TCP API.

The Ethernet interrupt does not call LwIP directly. It records pending Ethernet work, which the application main loop processes through `lwip_eth_interface_service()`. The application must call both this service function and `sys_check_timeouts()` frequently and must not block the main loop.

The low-level Ethernet interface is the No_OS adapter. It allocates and releases LwIP pbufs, handles DMA completion, and polls PHY link state from the main context. Applications must not access LwIP or the Ethernet adapter concurrently from an ISR or another execution context.

This example intentionally accepts one active TCP connection. The raw API can support several connections, but every connection requires independent application state, pbuf ownership, backpressure handling, and close/error cleanup. A multi-connection application must define bounded connection resources before increasing the listener backlog.


## __2. Example configuration__

[![Configuration Manual](doc/configure_with-ConfigurationMa.svg)](https://dev.st.com/stm32cube-docs/examples/arch-v1/en/configure/config_toc.html "An offline version is also available in the STM32Cube firmware package.")

### __2.1. Block Diagram__

![Network setup](doc/ASCII_ditaa_network_setup2.png)

### __2.2. IPs configuration__

__LwIP__:

The LwIP stack runs without an operating system and uses the raw callback API:

- `NO_SYS=1`
- `SYS_LIGHTWEIGHT_PROT=0`
- IPv4, ARP, ICMP, TCP, and DHCP enabled
- UDP, IPv6, DNS, and mDNS disabled
- One STM32 Ethernet network interface

__ETH1 and LAN8742__:

ETH1 uses RMII mode with the LAN8742 PHY, RX channel 0, and TX channel 0. Ethernet interrupts record pending events, and the main loop performs packet processing.

### __2.3. Application configuration__

Connect the NUCLEO-C5A3ZG Ethernet interface to the same LAN as the host computer. Keep a DHCP server available on that LAN for dynamic addressing.

The default DHCP fallback configuration is:

- Board IPv4 address: `192.168.1.10`
- Netmask: `255.255.255.0`
- Gateway: `192.168.1.1`
- TCP echo port: `7`

This example uses DHCP with manual IPv4 fallback and does not use mDNS.


## __3. Hardware environment and setup__

### __3.1. Generic Setup__

The example requires an Ethernet cable, a LAN8742 PHY, and a host computer on the same IPv4 network. Connect the board Ethernet interface to a LAN that provides DHCP or supports the configured fallback subnet.

After programming the board, identify the board IPv4 address from the serial logs. Verify connectivity from a host on the same network:

```sh
ping <board-ipv4-address>
```

On Linux, use `nc` to send data to the TCP echo server:

```sh
nc <board-ipv4-address> 7
```

The board echoes text entered in the client. Disconnect the active client before opening another connection.

The automated test sends payload segments of different sizes and compares the received data byte-for-byte with each transmitted segment.

### __3.2. Specific board setups__

This section describes the exact hardware configuration of the project.

<details>
  <summary>On STM32C5 series.</summary>
  <details>
    <summary>On board NUCLEO-C5A3ZG.</summary>

  The project uses the following RMII and management signals:

  |  MCU pin  |    Signal name    |  User Label   |
  |:---------:|:-----------------:|:-------------:|
  |    PA5    |       GPIO        | MX_STATUS_LED |
  |    PH0    |    RCC_OSC_IN     |       -       |
  |    PH1    |    RCC_OSC_OUT    |       -       |
  |    PA2    |     USART2_TX     |       -       |
  |   PG12    |  ETH1_RMII_TXD1   |       -       |
  |   PG13    |  ETH1_RMII_TXD0   |       -       |
  |   PG11    |  ETH1_RMII_TX_EN  |       -       |
  |    PC5    |  ETH1_RMII_RXD1   |       -       |
  |    PC4    |  ETH1_RMII_RXD0   |       -       |
  |    PA1    | ETH1_RMII_REF_CLK |       -       |
  |    PD1    | ETH1_RMII_CRS_DV  |       -       |
  |   PE12    |     ETH1_MDIO     |       -       |
  |    PC1    |     ETH1_MDC      |       -       |
  |   PA10    |     ETH1_CLK      |       -       |

  The LAN8742 MDIO address is 0. ETH1 uses RX channel 0 and TX channel 0.

  </details>
</details>


## __4. Troubleshooting__

[![Troubleshooting](doc/debug_with-Troubleshooting.svg)](https://dev.st.com/stm32cube-docs/examples/arch-v1/en/debug/debug_toc.html "An offline version is also available in the STM32Cube firmware package.")

- Verify DHCP server availability on the LAN, or verify static fallback values in `application/app_config.h`.
- Verify the Ethernet cable and link LEDs before testing ping or TCP.
- Verify that the TCP client connects to `APP_TCP_ECHO_SERVER_PORT`.
- The example accepts one client at a time. Close the active client before connecting another one.


## __5. See Also__

[![SeeAlso](doc/go_further_with-STM32.svg)](https://dev.st.com/stm32cube-docs/examples/arch-v1/en/more/more_toc.html "An offline version is also available in the STM32Cube firmware package.")

The [STM32C5 HAL documentation](https://dev.st.com/stm32cube-docs/stm32c5xx-hal-drivers/latest/en/index.html) provides more information about the Ethernet HAL driver.

More information about STM32 software and tools is available in the [STM32 MCU Developer Zone](https://www.st.com/content/st_com/en/stm32-mcu-developer-zone/embedded-software.html).


## __6. License__

Copyright (c) 2026 STMicroelectronics.

This software is licensed under terms that can be found in the LICENSE file in the root directory of this software component. If no LICENSE file comes with this software, it is provided AS-IS.
