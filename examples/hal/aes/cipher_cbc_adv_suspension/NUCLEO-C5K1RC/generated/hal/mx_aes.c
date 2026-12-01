/**
  ******************************************************************************
  * @file           : mx_aes.c
  * @brief          : AES Peripheral initialization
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
#include "mx_aes.h"

/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
/* Private macros ------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
/* Private functions prototype------------------------------------------------*/
/* Exported variables by reference--------------------------------------------*/
static hal_aes_handle_t hAES;

const uint32_t AESKey[4] =
  {
    0x2B7E1516, 0x28AED2A6, 0xABF71588, 0x09CF4F3C
  };

uint32_t AESIV[4] =
  {
    0x00010203, 0x04050607, 0x08090A0B, 0x0C0D0E0F
  };

/******************************************************************************/
/* Exported functions for AES in HAL layer */
/******************************************************************************/
hal_aes_handle_t *mx_aes_init(void)
{
  if (HAL_AES_Init(&hAES, HAL_AES) != HAL_OK)
  {
    return NULL;
  }

  HAL_RCC_AES_EnableClock();

  if (HAL_AES_CBC_SetConfig(&hAES, AESIV) != HAL_OK)
  {
    return NULL;
  }

  if (HAL_AES_SetNormalKey(&hAES, HAL_AES_KEY_SIZE_128BIT, AESKey) != HAL_OK)
  {
    return NULL;
  }

  /* Enable the interruption for AES */
  HAL_CORTEX_NVIC_SetPriority(AES_IRQn, HAL_CORTEX_NVIC_PREEMP_PRIORITY_0, HAL_CORTEX_NVIC_SUB_PRIORITY_0);
  HAL_CORTEX_NVIC_EnableIRQ(AES_IRQn);
  return &hAES;
}

void mx_aes_deinit(void)
{
  /* Disable the interruption for AES */
  HAL_CORTEX_NVIC_DisableIRQ(AES_IRQn);

  (void)HAL_AES_DeInit(&hAES);

  HAL_RCC_AES_Reset();

  HAL_RCC_AES_DisableClock();
}

hal_aes_handle_t *mx_aes_gethandle(void)
{
  return &hAES;
}

/******************************************************************************/
/*                            AES global interrupt                            */
/******************************************************************************/
void AES_IRQHandler(void)
{
  HAL_AES_IRQHandler(&hAES);
}

