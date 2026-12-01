/**
  ******************************************************************************
  * @file           : mx_pwr.h
  * @brief          : Header for mx_pwr.c file.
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

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef MX_PWR_H
#define MX_PWR_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/* Includes ------------------------------------------------------------------*/
#include "stm32_ll.h"
#include "mx_def.h"

/* Exported types ------------------------------------------------------------*/
/* Exported constants --------------------------------------------------------*/
#define USE_PWR

/* Exported macros -----------------------------------------------------------*/
/* Exported variables --------------------------------------------------------*/
/* Exported functions ------------------------------------------------------- */
/******************************************************************************/
/* Exported functions for PWR in LL layer */
/******************************************************************************//**
  * @brief  Initialize PWR instance.
  * This function configures the hardware resources used in this example
  * @retval pointer to handle or NULL in case of failure
  */
system_status_t mx_pwr_init(void);

/**
  * @brief  De-initialize PWR instance.
  */
system_status_t mx_pwr_deinit(void);

/******************************************************************************/
/* Runtime APIs.                                                              */
/******************************************************************************/
system_status_t mx_pwr_enter_low_power(void);
system_status_t mx_pwr_exit_low_power(void);
uint32_t mx_pwr_system_was_low_power(void);
#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* MX_PWR_H */
