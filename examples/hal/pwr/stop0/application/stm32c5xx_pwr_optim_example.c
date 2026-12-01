/**
  ******************************************************************************
  * file           : stm32c5xx_pwr_optim_example.c
  * brief          : System configuration for STM32C5xx power consumption optimization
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
#include "pwr_optim_example.h"

/* Private functions prototype -----------------------------------------------*/

/** brief:  System configuration for typical power consumption.
  * retval: system status
  */
system_status_t PWR_SystemOptimization(void)
{
  if (mx_rccx_init() != SYSTEM_OK)
  {
    return SYSTEM_CLOCK_ERROR;
  }

  if (mx_pwrx_init() != SYSTEM_OK)
  {
    return SYSTEM_POWER_ERROR;
  }

  /* Disable Sleep clock */
  HAL_RCC_LP_LPDMA1_DisableClockInSleepMode();
#if defined(LPDMA2)
  HAL_RCC_LP_LPDMA2_DisableClockInSleepMode();
#endif /* LPDMA2 */
  HAL_RCC_LP_FLASH_DisableClockInSleepMode();
  HAL_RCC_LP_CRC_DisableClockInSleepMode();
  HAL_RCC_LP_CORDIC_DisableClockInSleepMode();
  HAL_RCC_LP_RAMCFG_DisableClockInSleepMode();
  HAL_RCC_LP_ICACHE1_DisableClockInSleepMode();
#if defined(ETH1)
  HAL_RCC_LP_ETH1CK_DisableClockInSleepMode();
  HAL_RCC_LP_ETH1_DisableClockInSleepMode();
  HAL_RCC_LP_ETH1TX_DisableClockInSleepMode();
  HAL_RCC_LP_ETH1RX_DisableClockInSleepMode();
#endif /* ETH1 */
  HAL_RCC_LP_SRAM2_DisableClockInSleepMode();
  HAL_RCC_LP_SRAM1_DisableClockInSleepMode();
  HAL_RCC_LP_GPIOA_DisableClockInSleepMode();
  HAL_RCC_LP_GPIOB_DisableClockInSleepMode();
  HAL_RCC_LP_GPIOC_DisableClockInSleepMode();
  HAL_RCC_LP_GPIOD_DisableClockInSleepMode();
  HAL_RCC_LP_GPIOE_DisableClockInSleepMode();
#if defined(GPIOF)
  HAL_RCC_LP_GPIOF_DisableClockInSleepMode();
#endif /* GPIOF */
#if defined(GPIOG)
  HAL_RCC_LP_GPIOG_DisableClockInSleepMode();
#endif /* GPIOG */
  HAL_RCC_LP_GPIOH_DisableClockInSleepMode();
  HAL_RCC_LP_ADC12_DisableClockInSleepMode();
  HAL_RCC_LP_DAC1_DisableClockInSleepMode();
#if defined(AES)
  HAL_RCC_LP_AES_DisableClockInSleepMode();
#endif /* AES */
  HAL_RCC_LP_HASH_DisableClockInSleepMode();
  HAL_RCC_LP_RNG_DisableClockInSleepMode();
#if defined(PKA)
  HAL_RCC_LP_PKA_DisableClockInSleepMode();
#endif /* PKA */
#if defined(SAES)
  HAL_RCC_LP_SAES_DisableClockInSleepMode();
#endif /* SAES */
#if defined(CCB)
  HAL_RCC_LP_CCB_DisableClockInSleepMode();
#endif /* CCB */
#if defined(ADC3)
  HAL_RCC_LP_ADC3_DisableClockInSleepMode();
#endif /* ADC3 */
#if defined(XSPI1)
  HAL_RCC_LP_XSPI1_DisableClockInSleepMode();
#endif /* XSPI1 */
  HAL_RCC_LP_TIM2_DisableClockInSleepMode();
#if defined(TIM3)
  HAL_RCC_LP_TIM3_DisableClockInSleepMode();
#endif /* TIM3 */
#if defined(TIM4)
  HAL_RCC_LP_TIM4_DisableClockInSleepMode();
#endif /* TIM4 */
#if defined(TIM5)
  HAL_RCC_LP_TIM5_DisableClockInSleepMode();
#endif /* TIM5 */
  HAL_RCC_LP_TIM6_DisableClockInSleepMode();
  HAL_RCC_LP_TIM7_DisableClockInSleepMode();
  HAL_RCC_LP_TIM12_DisableClockInSleepMode();
  HAL_RCC_LP_WWDG_DisableClockInSleepMode();
#if defined(OPAMP1)
  HAL_RCC_LP_OPAMP1_DisableClockInSleepMode();
#endif /* OPAMP1 */
  HAL_RCC_LP_SPI2_DisableClockInSleepMode();
#if defined(SPI3)
  HAL_RCC_LP_SPI3_DisableClockInSleepMode();
#endif /* SPI3 */
  HAL_RCC_LP_USART2_DisableClockInSleepMode();
#if defined(USART3)
  HAL_RCC_LP_USART3_DisableClockInSleepMode();
#endif /* USART3 */
  HAL_RCC_LP_UART4_DisableClockInSleepMode();
  HAL_RCC_LP_UART5_DisableClockInSleepMode();
#if defined(USART6)
  HAL_RCC_LP_USART6_DisableClockInSleepMode();
#endif /* USART6 */
#if defined(UART7)
  HAL_RCC_LP_UART7_DisableClockInSleepMode();
#endif /* UART7 */
  HAL_RCC_LP_I2C1_DisableClockInSleepMode();
#if defined(I2C2)
  HAL_RCC_LP_I2C2_DisableClockInSleepMode();
#endif /* I2C2 */
  HAL_RCC_LP_I3C1_DisableClockInSleepMode();
  HAL_RCC_LP_CRS_DisableClockInSleepMode();
  HAL_RCC_LP_COMP12_DisableClockInSleepMode();
#if defined(FDCAN1)
  HAL_RCC_LP_FDCAN_DisableClockInSleepMode();
#endif /* FDCAN1 */
  HAL_RCC_LP_TIM1_DisableClockInSleepMode();
  HAL_RCC_LP_SPI1_DisableClockInSleepMode();
  HAL_RCC_LP_TIM8_DisableClockInSleepMode();
  HAL_RCC_LP_USART1_DisableClockInSleepMode();
  HAL_RCC_LP_TIM15_DisableClockInSleepMode();
#if defined(TIM16)
  HAL_RCC_LP_TIM16_DisableClockInSleepMode();
#endif /* TIM16 */
#if defined(TIM17)
  HAL_RCC_LP_TIM17_DisableClockInSleepMode();
#endif /* TIM17 */
#if defined(USB_DRD_FS_BASE)
  HAL_RCC_LP_USB_DisableClockInSleepMode();
#endif /* USB_DRD_FS_BASE */
  HAL_RCC_LP_SBS_DisableClockInSleepMode();
  HAL_RCC_LP_LPUART1_DisableClockInSleepMode();
#if defined(LPTIM1)
  HAL_RCC_LP_LPTIM1_DisableClockInSleepMode();
#endif /* LPTIM1 */
  HAL_RCC_LP_RTCAPB_DisableClockInSleepMode();

  /* Disable Stop clock */
#if defined(ETH1)
  HAL_RCC_LP_ETH1CK_DisableClockInStopMode();
  HAL_RCC_LP_ETH1_DisableClockInStopMode();
  HAL_RCC_LP_ETH1TX_DisableClockInStopMode();
  HAL_RCC_LP_ETH1RX_DisableClockInStopMode();
#endif /* ETH1 */
  HAL_RCC_LP_SRAM2_DisableClockInStopMode();
  HAL_RCC_LP_SRAM1_DisableClockInStopMode();
  HAL_RCC_LP_DAC1_DisableClockInStopMode();
  HAL_RCC_LP_SPI2_DisableClockInStopMode();
#if defined(SPI3)
  HAL_RCC_LP_SPI3_DisableClockInStopMode();
#endif /* SPI3 */
  HAL_RCC_LP_USART2_DisableClockInStopMode();
#if defined(USART3)
  HAL_RCC_LP_USART3_DisableClockInStopMode();
#endif /* USART3 */
  HAL_RCC_LP_UART4_DisableClockInStopMode();
  HAL_RCC_LP_UART5_DisableClockInStopMode();
#if defined(USART6)
  HAL_RCC_LP_USART6_DisableClockInStopMode();
#endif /* USART6 */
#if defined(UART7)
  HAL_RCC_LP_UART7_DisableClockInStopMode();
#endif /* UART7 */
  HAL_RCC_LP_I2C1_DisableClockInStopMode();
#if defined(I2C2)
  HAL_RCC_LP_I2C2_DisableClockInStopMode();
#endif /* I2C2 */
  HAL_RCC_LP_I3C1_DisableClockInStopMode();
  HAL_RCC_LP_COMP12_DisableClockInStopMode();
  HAL_RCC_LP_SPI1_DisableClockInStopMode();
  HAL_RCC_LP_USART1_DisableClockInStopMode();
#if defined(USB_DRD_FS_BASE)
  HAL_RCC_LP_USB_DisableClockInStopMode();
#endif /* USB_DRD_FS_BASE */
  HAL_RCC_LP_LPUART1_DisableClockInStopMode();
#if defined(LPTIM1)
  HAL_RCC_LP_LPTIM1_DisableClockInStopMode();
#endif /* LPTIM1 */
  HAL_RCC_LP_RTCAPB_DisableClockInStopMode();

  /* Disable buses clock */
  HAL_RCC_AHB1_DisableBusClock();
#if defined(XSPI1)
  HAL_RCC_AHB4_DisableBusClock();
#endif /* XSPI1 */
  HAL_RCC_APB1_DisableBusClock();
  HAL_RCC_APB2_DisableBusClock();
  HAL_RCC_APB3_DisableBusClock();

  return SYSTEM_OK;
}
