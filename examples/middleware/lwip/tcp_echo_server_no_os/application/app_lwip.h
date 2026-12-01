/**
  ******************************************************************************
  * file           : app_lwip.h
  * brief          : No_OS LwIP application interface.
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
#ifndef APP_LWIP_H
#define APP_LWIP_H

/* Includes ------------------------------------------------------------------*/
#include <stdbool.h>

#include "example.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/* Exported types ------------------------------------------------------------*/
/* Exported constants --------------------------------------------------------*/
/* Exported macros -----------------------------------------------------------*/
/* Exported functions ------------------------------------------------------- */
/**
  * brief:  Initialize the No_OS LwIP application.
  * retval: Example status.
  */
app_status_t app_lwip_init(void);

/**
  * brief:  Service Ethernet events and LwIP timeouts.
  * retval: None.
  */
void app_lwip_service(void);

/**
  * brief:  Check whether the IPv4 address is ready.
  * retval: true when an IPv4 address is available, otherwise false.
  */
bool app_lwip_is_ip_ready(void);

/**
  * brief:  Deinitialize the No_OS LwIP application.
  * retval: Example status.
  */
app_status_t app_lwip_deinit(void);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* APP_LWIP_H */
