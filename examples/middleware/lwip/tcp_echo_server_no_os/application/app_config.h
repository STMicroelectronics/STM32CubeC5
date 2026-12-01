/**
  ******************************************************************************
  * file           : app_config.h
  * brief          : This file provides the configuration file for the application.
  ******************************************************************************
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef APP_CONFIG_H
#define APP_CONFIG_H

/* Includes ------------------------------------------------------------------*/

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/* Exported types ------------------------------------------------------------*/
/* Exported constants --------------------------------------------------------*/
/* Exported macros -----------------------------------------------------------*/
/* DHCP timeout in milliseconds before static fallback. */
#ifndef APP_LWIP_DHCP_TIMEOUT_MS
#define APP_LWIP_DHCP_TIMEOUT_MS                 20000U
#endif /* APP_LWIP_DHCP_TIMEOUT_MS */

/* Manual IPv4 address to set in case of DHCP timeout. */
#ifndef APP_LWIP_MANUAL_IP_ADDR
#define APP_LWIP_MANUAL_IP_ADDR                  "192.168.1.10"
#endif /* APP_LWIP_MANUAL_IP_ADDR */

/* Manual netmask to set in case of DHCP timeout. */
#ifndef APP_LWIP_MANUAL_NETMASK
#define APP_LWIP_MANUAL_NETMASK                  "255.255.255.0"
#endif /* APP_LWIP_MANUAL_NETMASK */

/* Manual gateway to set in case of DHCP timeout. */
#ifndef APP_LWIP_MANUAL_GW_ADDR
#define APP_LWIP_MANUAL_GW_ADDR                  "192.168.1.1"
#endif /* APP_LWIP_MANUAL_GW_ADDR */

/* Manual DNS server to set in case of DHCP timeout. */
#ifndef APP_LWIP_MANUAL_DNS_ADDR
#define APP_LWIP_MANUAL_DNS_ADDR                 "0.0.0.0"
#endif /* APP_LWIP_MANUAL_DNS_ADDR */

/* TCP Echo Server IP port. */
#ifndef APP_TCP_ECHO_SERVER_PORT
#define APP_TCP_ECHO_SERVER_PORT                 7U
#endif /* APP_TCP_ECHO_SERVER_PORT */

/* Only one connection is accepted by this No_OS example. */
#ifndef APP_TCP_ECHO_SERVER_BACKLOG
#define APP_TCP_ECHO_SERVER_BACKLOG              1U
#endif /* APP_TCP_ECHO_SERVER_BACKLOG */

#ifndef APP_TCP_ECHO_SERVER_POLL_INTERVAL
#define APP_TCP_ECHO_SERVER_POLL_INTERVAL        2U
#endif /* APP_TCP_ECHO_SERVER_POLL_INTERVAL */

/* Exported functions ------------------------------------------------------- */

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* APP_CONFIG_H */
