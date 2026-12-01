/**
  ******************************************************************************
  * @file    low_level_rng.c
  * @brief   Low Level Interface module to use STM32 RNG Ip
  *          This file provides mbed-crypto random generataor
  *
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2023-2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
#include "boot_hal_cfg.h"
#include "low_level_rng.h"
#include "boot_hal_utils.h"

extern void Error_Handler(void);

/* Timeout for generation in millisecond */
#define RNG_TIMEOUT_VALUE        10U
#define RNG_GENERATION_TIMEOUT   10U

void RNG_Init(void)
{
  hal_rng_handle_t *p_hrng = NULL;
  p_hrng = mx_rot_rng_init();
  if (p_hrng == NULL)
  {
    Error_Handler();
  }
  HAL_RCC_SAES_EnableClock();
}

void RNG_GetBytes(uint8_t *output, size_t length, size_t *output_length)
{
  uint32_t i = 0U;
  uint8_t random[4U] = {0U};
  uint32_t *p_rnd = (uint32_t *)random;

  hal_rng_handle_t *p_hrng = mx_rot_rng_gethandle();

  if ((output == NULL) || (output_length == NULL))
  {
    Error_Handler();
  }

  *output_length = 0;

  while (*output_length < length)
  {
    if (HAL_RNG_GenerateRandomNumber(p_hrng, p_rnd, 1U, RNG_GENERATION_TIMEOUT) != HAL_OK)
    {
      if (HAL_RNG_GetLastErrorCodes(p_hrng) != HAL_RNG_ERROR_SEED)
      {
        Error_Handler();
      }
      if (HAL_RNG_RecoverSeedError(p_hrng) != HAL_OK)
      {
        Error_Handler();
      }
    }
    else
    {
      for (i = 0U; (i < ARRAY_SIZE(random)) && (*output_length < length) ; i++)
      {
        *output++ = random[i];
        *output_length += 1;
        random[i] = 0;
      }
    }
  }
}
