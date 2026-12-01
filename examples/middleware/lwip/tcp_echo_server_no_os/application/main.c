/**
  ******************************************************************************
  * file           : main.c
  * brief          : Main program body
  *                  main() calls the target system initialization,
  *                  then calls the example entry point.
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
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "mx_basic_stdio_app.h"

/* Private variables ---------------------------------------------------------*/
app_status_t ExecStatus = EXEC_STATUS_UNKNOWN; /* application status */

int main(void)
{
  /** System Init: this generated code placed in targets folder initializes your system.
    * It calls the initialization (and sets the initial configuration) of the peripherals.
    */
  if (mx_system_init() != SYSTEM_OK)
  {
    ExecStatus = EXEC_STATUS_ERROR;
  }
  else
  {
#if defined(USE_TRACE) && (USE_TRACE != 0)
    mx_basic_stdio_init();
#endif /* USE_TRACE */

    /** ########## Step 1 ##########
      * Initializes the No_OS application.
      */
    PRINTF("[INFO] Starting LwIP TCP echo server No_OS example\n");
    ExecStatus = app_init();
  }

  /** ########## Step 2 ##########
    * Runs the No_OS application processing loop.
    */
  while (ExecStatus != EXEC_STATUS_ERROR)
  {
    ExecStatus = app_process();
  }

  while (1)
  {
    led_on(MX_STATUS_LED);
    HAL_Delay(50);
    led_off(MX_STATUS_LED);
    HAL_Delay(2000);
  }
}

void HardFault_Handler(void)
{
  ExecStatus = EXEC_STATUS_ERROR;
  led_off(MX_STATUS_LED);
  while (1)
  {
  }
}