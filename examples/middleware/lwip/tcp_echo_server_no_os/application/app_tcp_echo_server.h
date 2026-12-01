/**
  ******************************************************************************
  * file           : app_tcp_echo_server.h
  * brief          : TCP echo server interface.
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
#ifndef APP_TCP_ECHO_SERVER_H
#define APP_TCP_ECHO_SERVER_H

/* Includes ------------------------------------------------------------------*/
#include "example.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/* Exported types ------------------------------------------------------------*/
/* Exported constants --------------------------------------------------------*/
/* Exported macros -----------------------------------------------------------*/
/* Exported functions ------------------------------------------------------- */
/**
  * brief:  Start the raw TCP echo server.
  * retval: Example status.
  */
app_status_t app_tcp_echo_server_start(void);

/**
  * brief:  Stop the raw TCP echo server.
  * retval: None.
  */
void app_tcp_echo_server_stop(void);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* APP_TCP_ECHO_SERVER_H */
