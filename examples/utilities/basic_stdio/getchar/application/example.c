/**
  ******************************************************************************
  * file           : example.c
  * brief          : example program body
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
#include "example.h"
#include <inttypes.h>
#include <stdio.h> /* printf */

/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/

/* Private functions prototype -----------------------------------------------*/
app_status_t app_init(void)
{
  /** ########## Step 1 ##########
    * Initializes Basic stdio after the system initialization performed by main().
    */
  if (mx_basic_stdio_init() != SYSTEM_OK)
  {
    return EXEC_STATUS_ERROR;
  }

  return EXEC_STATUS_INIT_OK;
} /* end app_init */


app_status_t app_process(void)
{
  int32_t received = 0;

  /** ########## Step 2 ##########
    * The application asks the user to enter one character through the UART.
    */
  printf("Type a character:\n");
  received = getchar();

  /** ########## Step 3 ##########
    * The application displays the character received from the UART.
    */
  printf("received: %" PRId32 "\n", received);

  /** ########## Step 4 ##########
    * Return success so main() starts the next blocking input cycle.
    */
  return EXEC_STATUS_OK;
} /* end app_process */


app_status_t app_deinit(void)
{
  /* No peripheral is de-initialized by the application layer. */
  return EXEC_STATUS_OK;
} /* end app_deinit */
