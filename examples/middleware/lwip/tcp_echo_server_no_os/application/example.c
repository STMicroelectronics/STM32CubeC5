/**
  ******************************************************************************
  * file           : example.c
  * brief          : Example program body.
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
#include "example.h"

#include "app_lwip.h"
#include "app_tcp_echo_server.h"

app_status_t AppServerStatus = EXEC_STATUS_INIT_OK; /* TCP server startup status */

app_status_t app_init(void)
{
  app_status_t return_status = EXEC_STATUS_ERROR;

  /** ########## Step 1 ##########
    * Initializes the LwIP stack.
    */
  if (app_lwip_init() == EXEC_STATUS_OK)
  {
    AppServerStatus = EXEC_STATUS_INIT_OK;
    return_status = EXEC_STATUS_INIT_OK;
  }

  return return_status;
}

app_status_t app_process(void)
{
  /** ########## Step 2 ##########
    * Services Ethernet events and LwIP timers from the No_OS main loop.
    */
  app_lwip_service();

  if ((AppServerStatus == EXEC_STATUS_INIT_OK) && app_lwip_is_ip_ready())
  {
    /** ########## Step 3 ##########
      * Starts TCP echo server after IPv4 address acquisition.
      */
    AppServerStatus = app_tcp_echo_server_start();

    if (AppServerStatus != EXEC_STATUS_OK)
    {
      return EXEC_STATUS_ERROR;
    }
  }

  return EXEC_STATUS_OK;
}

app_status_t app_deinit(void)
{
  app_status_t return_status;

  app_tcp_echo_server_stop();
  return_status = app_lwip_deinit();

  return return_status;
}