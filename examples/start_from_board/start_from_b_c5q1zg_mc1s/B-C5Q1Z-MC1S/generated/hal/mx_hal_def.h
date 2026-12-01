/**
  ******************************************************************************
  * @file           : mx_hal_def.h
  * @brief          : Exporting peripherals initialization
  *                   Include entry for the target folder to the application.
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
#ifndef MX_HAL_DEF_H
#define MX_HAL_DEF_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/* Includes ------------------------------------------------------------------*/
#include "mx_def.h"
#include "stm32_hal.h"
#include "mx_adc2.h"
#include "mx_cortex_mpu.h"
#include "mx_cortex_nvic.h"
#include "mx_gpio_default.h"
#include "mx_icache.h"
#include "mx_rcc.h"
#include "mx_usart1.h"
#include "mx_xspi1.h"
/* Exported types ------------------------------------------------------------*/
/* Exported constants --------------------------------------------------------*/
/* Exported macros -----------------------------------------------------------*/

/* ########### Aliases to initialization functions ########### */

  /* ***********************************************************
      ADC2: aliases for initialization functions
    *********************************************************** */

/**
  * @brief  Initialize the mx_adc2 with HAL layer
  *         Name of the User label:
  *                   mx_example_adc
  * @retval hal_adc_handle_t Pointer on the handle on the ADC2 instance
  */
#define mx_example_adc_init mx_adc2_init

  /* *************************************************************
    Cortex_MPU: No software label has been defined for this peripheral instance
      in the STM32CubeMX2 configuration panel.
      As a result, no aliases are generated for mx_cortex_mpu_init
    ************************************************************* */

  /* *************************************************************
    Cortex_NVIC: No software label has been defined for this peripheral instance
      in the STM32CubeMX2 configuration panel.
      As a result, no aliases are generated for mx_cortex_nvic_init
    ************************************************************* */

  /* ***********************************************************
      gpio_default: aliases for initialization functions
    *********************************************************** */

/**
  * @brief  Initialize the mx_gpio_default with HAL layer
  *         Name of the User label:
  *                   mx_gpio_button
  * @retval system_status_t Value based on the system_status_t
  */
#define mx_gpio_button_init mx_gpio_default_init

  /* *************************************************************
    ICACHE: No software label has been defined for this peripheral instance
      in the STM32CubeMX2 configuration panel.
      As a result, no aliases are generated for mx_icache_init
    ************************************************************* */

  /* *************************************************************
    RCC: No software label has been defined for this peripheral instance
      in the STM32CubeMX2 configuration panel.
      As a result, no aliases are generated for mx_rcc_init
    ************************************************************* */

  /* *************************************************************
    USART1: No software label has been defined for this peripheral instance
      in the STM32CubeMX2 configuration panel.
      As a result, no aliases are generated for mx_usart1_uart_init
    ************************************************************* */

  /* ***********************************************************
      XSPI1: aliases for initialization functions
    *********************************************************** */

/**
  * @brief  Initialize the mx_xspi1 with HAL layer
  *         Name of the User label:
  *                   mx_xspi
  * @retval hal_xspi_handle_t Pointer on the handle on the XSPI1 instance
  */
#define mx_xspi_init mx_xspi1_init

/* ########################################################### */

/* ########### Aliases to De-Initialization functions ########### */

  /* ***********************************************************
      ADC2: aliases for De-Initialization functions
    *********************************************************** */

/**
  * @brief  De-Initialize the mx_adc2 with HAL layer
  *         Name of the User label:
  *                   mx_example_adc
  */
#define mx_example_adc_deinit mx_adc2_deinit

  /* *************************************************************
    Cortex_MPU: No software label has been defined for this peripheral instance
      in the STM32CubeMX2 configuration panel.
      As a result, no aliases are generated for mx_cortex_mpu_deinit
    ************************************************************* */

  /* *************************************************************
    Cortex_NVIC: No software label has been defined for this peripheral instance
      in the STM32CubeMX2 configuration panel.
      As a result, no aliases are generated for mx_cortex_nvic_deinit
    ************************************************************* */

  /* ***********************************************************
      gpio_default: aliases for De-Initialization functions
    *********************************************************** */

/**
  * @brief  De-Initialize the mx_gpio_default with HAL layer
  *         Name of the User label:
  *                   mx_gpio_button
  */
#define mx_gpio_button_deinit mx_gpio_default_deinit

  /* *************************************************************
    ICACHE: No software label has been defined for this peripheral instance
      in the STM32CubeMX2 configuration panel.
      As a result, no aliases are generated for mx_icache_deinit
    ************************************************************* */

  /* *************************************************************
    USART1: No software label has been defined for this peripheral instance
      in the STM32CubeMX2 configuration panel.
      As a result, no aliases are generated for mx_usart1_uart_deinit
    ************************************************************* */

  /* ***********************************************************
      XSPI1: aliases for De-Initialization functions
    *********************************************************** */

/**
  * @brief  De-Initialize the mx_xspi1 with HAL layer
  *         Name of the User label:
  *                   mx_xspi
  */
#define mx_xspi_deinit mx_xspi1_deinit

/* ########################################################### */

/* ########### Aliases to get HAL handle functions ########### */

  /* ***********************************************************
      ADC2: aliases for get handle functions
    *********************************************************** *//**
  * @brief  Get the HAL handle for ADC2
  *         Name of the User label:
  *                   mx_example_adc
  * @retval hal_adc_handle_t Pointer on the handle on the ADC2 instance
  */
#define mx_example_adc_gethandle mx_adc2_gethandle

  /* *************************************************************
    gpio_default / EXTI15: No EXTI software label has been defined for this peripheral instance
      in the STM32CubeMX2 configuration panel.
      As a result, no aliases are generated for mx_gpio_default_exti15_gethandle
    ************************************************************* */

  /* *************************************************************
    ICACHE: No software label has been defined for this peripheral instance
      in the STM32CubeMX2 configuration panel.
      As a result, no aliases are generated for mx_icache_gethandle
    ************************************************************* */

  /* *************************************************************
    USART1: No software label has been defined for this peripheral instance
      in the STM32CubeMX2 configuration panel.
      As a result, no aliases are generated for mx_usart1_uart_gethandle
    ************************************************************* */

  /* ***********************************************************
      XSPI1: aliases for get handle functions
    *********************************************************** *//**
  * @brief  Get the HAL handle for XSPI1
  *         Name of the User label:
  *                   mx_xspi
  * @retval hal_xspi_handle_t Pointer on the handle on the XSPI1 instance
  */
#define mx_xspi_gethandle mx_xspi1_gethandle

/* ########################################################### */

/* ########### Aliases to get IRQ Handlers functions ########### */
  /* ########################################################### */

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* MX_HAL_DEF_H */
