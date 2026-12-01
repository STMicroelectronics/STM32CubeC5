/**
  ******************************************************************************
  * @file           : mx_gpio_default.c
  * @brief          : gpio_default Peripheral initialization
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
#include "mx_gpio_default.h"

/* Exported types ------------------------------------------------------------*/
/* Exported constants --------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
/* Private functions ---------------------------------------------------------*/
/* Exported variables by reference -------------------------------------------*/

/******************************************************************************/
/* Exported functions for GPIO in LL layer                                   */
/******************************************************************************/
system_status_t mx_gpio_default_init(void)
{
  /* Enable peripherals and GPIO Clocks #################################*/
  LL_AHB2_GRP1_EnableClock(LL_AHB2_GRP1_PERIPH_GPIOA | LL_AHB2_GRP1_PERIPH_GPIOC | LL_AHB2_GRP1_PERIPH_GPIOG);

  /*
    GPIO pin labels :
    PA5   ---------> PA5, MX_STATUS_LED
    */

  /* Initialize the output state */
  LL_GPIO_WriteOutputPin(PA5_PORT, PA5_PIN, LL_GPIO_PIN_RESET);

  /* Configure IO output speed (Low, Medium, High or Very-High) */
  LL_GPIO_SetPinSpeed(PA5_PORT, PA5_PIN, LL_GPIO_SPEED_FREQ_LOW);

  /* Configure IO output type (Push-Pull or Open-Drain) */
  LL_GPIO_SetPinOutputType(PA5_PORT, PA5_PIN, LL_GPIO_OUTPUT_PUSHPULL);

  /* Activate the Pull-up, Pull-down resistor, or No pull for the current IO */
  LL_GPIO_SetPinPull(PA5_PORT, PA5_PIN, LL_GPIO_PULL_NO);

  /* Configure PA5 GPIO pin in output mode */
  LL_GPIO_SetPinMode(PA5_PORT, PA5_PIN, LL_GPIO_MODE_OUTPUT);

  /*
    GPIO pin labels :
    PC13  ---------> PC13
    */

  /* Activate the Pull-up, Pull-down resistor, or No pull for the current IO */
  LL_GPIO_SetPinPull(PC13_PORT, PC13_PIN, LL_GPIO_PULL_NO);

  /* Configure PC13 GPIO pin in input mode */
  LL_GPIO_SetPinMode(PC13_PORT, PC13_PIN, LL_GPIO_MODE_INPUT);

  /*
    GPIO pin labels :
    PG14  ---------> PG14
    PG15  ---------> PG15
    */

  /* Activate the Pull-up, Pull-down resistor, or No pull for the current IO */
  LL_GPIO_SetPinPull(PG14_PORT, PG14_PIN, LL_GPIO_PULL_NO);
  LL_GPIO_SetPinPull(PG15_PORT, PG15_PIN, LL_GPIO_PULL_NO);

  /* Configure PG14, PG15 GPIO pins in analog mode */
  LL_GPIO_SetPinMode(PG14_PORT, PG14_PIN, LL_GPIO_MODE_ANALOG);
  LL_GPIO_SetPinMode(PG15_PORT, PG15_PIN, LL_GPIO_MODE_ANALOG);

  LL_EXTI_EnableRisingTrig_0_31(LL_EXTI_LINE_13);
  LL_EXTI_DisableFallingTrig_0_31(LL_EXTI_LINE_13);

  /* Compute the EXTI source register and configure the corresponding GPIO port */
  LL_EXTI_SetEXTISource(LL_EXTI_GPIO_PORTC, LL_EXTI_GPIO_LINE13);

  /* Set line 13 Interrupt priority */
  NVIC_SetPriority(EXTI13_IRQn, NVIC_EncodePriority(NVIC_GetPriorityGrouping(), 0, 0));
  NVIC_EnableIRQ(EXTI13_IRQn);

  return SYSTEM_OK;
}

system_status_t mx_gpio_default_deinit(void)
{
  /*
    GPIO pin labels :
    PA5   ---------> PA5, MX_STATUS_LED
    */

  /* Configure IO in Analog Mode */
  LL_GPIO_SetPinMode(PA5_PORT, PA5_PIN, LL_GPIO_MODE_ANALOG);

  /* Configure the default Alternate Function in current IO */
  LL_GPIO_SetAFPin_0_7(PA5_PORT, PA5_PIN, LL_GPIO_AF_0);

  /* Configure the default value for IO Speed */
  LL_GPIO_SetPinSpeed(PA5_PORT, PA5_PIN, LL_GPIO_SPEED_FREQ_LOW);

  /* Configure the default value IO Output Type */
  LL_GPIO_SetPinOutputType(PA5_PORT, PA5_PIN, LL_GPIO_OUTPUT_PUSHPULL);

  /* Deactivate the Pull-up and Pull-down resistor for the current IO */
  LL_GPIO_SetPinPull(PA5_PORT, PA5_PIN, LL_GPIO_PULL_NO);

  /* Reset the current IO output state */
  LL_GPIO_ResetOutputPin(PA5_PORT, PA5_PIN);

  /*
    GPIO pin labels :
    PC13  ---------> PC13
    */

  LL_EXTI_DisableIT_0_31(LL_EXTI_LINE_13);
  LL_EXTI_DisableEvent_0_31(LL_EXTI_LINE_13);
  LL_EXTI_DisableRisingTrig_0_31(LL_EXTI_LINE_13);
  LL_EXTI_DisableFallingTrig_0_31(LL_EXTI_LINE_13);
  LL_EXTI_ClearRisingFlag_0_31(LL_EXTI_LINE_13);
  LL_EXTI_ClearFallingFlag_0_31(LL_EXTI_LINE_13);

  /* Reset the EXTI source */
  LL_EXTI_SetEXTISource(LL_EXTI_GPIO_PORTA, LL_EXTI_GPIO_LINE13);

  /* set line 13 Interrupt priority */
  NVIC_DisableIRQ(EXTI13_IRQn);

  /* Configure IO in Analog Mode */
  LL_GPIO_SetPinMode(PC13_PORT, PC13_PIN, LL_GPIO_MODE_ANALOG);

  /* Configure the default Alternate Function in current IO */
  LL_GPIO_SetAFPin_8_15(PC13_PORT, PC13_PIN, LL_GPIO_AF_0);

  /* Configure the default value for IO Speed */
  LL_GPIO_SetPinSpeed(PC13_PORT, PC13_PIN, LL_GPIO_SPEED_FREQ_LOW);

  /* Configure the default value IO Output Type */
  LL_GPIO_SetPinOutputType(PC13_PORT, PC13_PIN, LL_GPIO_OUTPUT_PUSHPULL);

  /* Deactivate the Pull-up and Pull-down resistor for the current IO */
  LL_GPIO_SetPinPull(PC13_PORT, PC13_PIN, LL_GPIO_PULL_NO);

  /* Reset the current IO output state */
  LL_GPIO_ResetOutputPin(PC13_PORT, PC13_PIN);

  /*
    GPIO pin labels :
    PG14  ---------> PG14
    PG15  ---------> PG15
    */

  /* Configure IO in Analog Mode */
  LL_GPIO_SetPinMode(PG14_PORT, PG14_PIN, LL_GPIO_MODE_ANALOG);
  LL_GPIO_SetPinMode(PG15_PORT, PG15_PIN, LL_GPIO_MODE_ANALOG);

  /* Configure the default Alternate Function in current IO */
  LL_GPIO_SetAFPin_8_15(PG14_PORT, PG14_PIN, LL_GPIO_AF_0);
  LL_GPIO_SetAFPin_8_15(PG15_PORT, PG15_PIN, LL_GPIO_AF_0);

  /* Configure the default value for IO Speed */
  LL_GPIO_SetPinSpeed(PG14_PORT, PG14_PIN, LL_GPIO_SPEED_FREQ_LOW);
  LL_GPIO_SetPinSpeed(PG15_PORT, PG15_PIN, LL_GPIO_SPEED_FREQ_LOW);

  /* Configure the default value IO Output Type */
  LL_GPIO_SetPinOutputType(GPIOG, PG14_PIN | PG15_PIN, LL_GPIO_OUTPUT_PUSHPULL);

  /* Deactivate the Pull-up and Pull-down resistor for the current IO */
  LL_GPIO_SetPinPull(PG14_PORT, PG14_PIN, LL_GPIO_PULL_NO);
  LL_GPIO_SetPinPull(PG15_PORT, PG15_PIN, LL_GPIO_PULL_NO);

  /* Reset the current IO output state */
  LL_GPIO_ResetOutputPin(GPIOG, PG14_PIN | PG15_PIN);

  return SYSTEM_OK;
}

/******************************************************************************/
/*          EXTI Line13 interrupt is managed directly in user code.           */
/******************************************************************************/
/* void EXTI13_IRQHandler(void)
{
}
  */
