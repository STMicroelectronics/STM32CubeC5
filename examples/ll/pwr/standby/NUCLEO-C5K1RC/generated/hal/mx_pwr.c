/**
  ******************************************************************************
  * @file           : mx_pwr.c
  * @brief          : PWR Peripheral initialization
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the mx_stm32c5xx_hal_drivers_license.md file
  * in the same directory as the generated code.
  * If no mx_stm32c5xx_hal_drivers_license.md file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include "mx_pwr.h"
/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
/* Private macros ------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
/* Private functions prototype------------------------------------------------*/

/******************************************************************************/
/* Exported functions for PWR in LL layer                                    */
/******************************************************************************/

system_status_t mx_pwr_init(void)
{
  /****************************************************************************/
  /* Configuration of RAM retention                                           */
  /****************************************************************************/
  /* For SRAM1 in stop mode, memory retention is disabled */
  LL_PWR_DisableMemoryStopRetention(LL_PWR_SRAM1_STOP_RETENTION);

  /* For SRAM2 in stop mode, memory retention is disabled */
  LL_PWR_DisableMemoryStopRetention(LL_PWR_SRAM2_STOP_RETENTION);

  /****************************************************************************/
  /* Wake-up pins configuration                                               */
  /****************************************************************************/
  /* Configuration of selected wake-up pins with pull DOWN and HIGH polarity */
  /* LL_PWR_SetWakeUpPinPolarity(LL_PWR_WAKEUP_PIN_4, LL_PWR_WAKEUP_PIN_POLARITY_HIGH); */ /* Configuration matches register reset state at startup. */
  LL_PWR_SetWakeUpPinPull(LL_PWR_WAKEUP_PIN_4, LL_PWR_WAKEUP_PIN_PULL_DOWN);

  /****************************************************************************/
  /* Enable all configured wake-up pins                                       */
  /****************************************************************************/
  LL_PWR_EnableWakeUpPin(LL_PWR_WAKEUP_PIN_4);

  return SYSTEM_OK;
}

system_status_t mx_pwr_deinit(void)
{
  /****************************************************************************/
  /* Disable all configured wake-up pins                                      */
  /****************************************************************************/
  LL_PWR_DisableWakeUpPin(LL_PWR_WAKEUP_PIN_4);

  return SYSTEM_OK;
}
