/**
  ******************************************************************************
  * @file           : mx_i2c1.h
  * @brief          : Header for mx_i2c1.c file.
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
#ifndef MX_I2C1_H
#define MX_I2C1_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/* Includes ------------------------------------------------------------------*/
#include "stm32_ll.h"

/* Exported types ------------------------------------------------------------*/
/* Exported constants --------------------------------------------------------*/
#define USE_I2C1

/* I2C1 TX / LPDMA1_CH0 DMA channel aliases */
#define MX_LPDMAX_CHX_CH                      LL_LPDMA1_CH0

/* I2C1 RX / LPDMA1_CH1 DMA channel aliases */
#define MX_LPDMAX_CHY_CH                      LL_LPDMA1_CH1

/* Exported macros -----------------------------------------------------------*/
/* Exported variables --------------------------------------------------------*/
/* Exported functions ------------------------------------------------------- */
/******************************************************************************/
/* Exported functions for I2C in LL layer */
/******************************************************************************/
/**
  * @brief mx_i2c1_i2c init function
  * This function configures the hardware resources used in this example
  * @retval pointer to handle or NULL in case of failure
  */
I2C_TypeDef *mx_i2c1_i2c_init(void);

/**
  * @brief  De-initialize i2c1 instance and return it.
  */
void mx_i2c1_i2c_deinit(void);

/******************************************************************************/
/*           I2C1 event interrupt is managed directly in user code.           */
/******************************************************************************/
/* void I2C1_EV_IRQHandler(void); */

/******************************************************************************/
/*           I2C1 error interrupt is managed directly in user code.           */
/******************************************************************************/
/* void I2C1_ERR_IRQHandler(void); */

/******************************************************************************/
/*     LPDMA1 channel0 global interrupt is managed directly in user code.     */
/******************************************************************************/
/* void LPDMA1_CH0_IRQHandler(void); */

/******************************************************************************/
/*     LPDMA1 channel1 global interrupt is managed directly in user code.     */
/******************************************************************************/
/* void LPDMA1_CH1_IRQHandler(void); */
#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* MX_I2C1_H */
