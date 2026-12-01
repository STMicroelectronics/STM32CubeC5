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

/* Private define ------------------------------------------------------------*/
#define FLASH_QW_COUNT         4U

#define HDPEXT_PAGE_COUNT           1U

/* Private variables ---------------------------------------------------------*/
hal_flash_handle_t *pFLASH;  /* pointer referencing the FLASH handle from the generated code */

/* Buffer placed in non_hdp_area section. */
__attribute__((section("non_hdp_area")))
static const uint32_t NoHDPDataBuffer[FLASH_QW_COUNT] =
{
  0x12345678U, 0x87654321U, 0xABCDEF01U, 0x10FEDCBAU
};
/* Buffer placed in hdp_area section */
__attribute__((section("hdp_area")))
static const uint32_t HDPDataBuffer[FLASH_QW_COUNT] =
{
  0x11111111U, 0x22222222U, 0x33333333U, 0x44444444U
};
/* Buffer placed in hdpext_area section */
__attribute__((section("hdpext_area")))
static const uint32_t HDPExtDataBuffer[FLASH_QW_COUNT] =
{
  0xAAAA5555U, 0xBBBB6666U, 0xCCCC7777U, 0xDDDD8888U
};

/* Expected contents of the non_hdp_area buffer */
static const uint32_t NoHDPExpectedData[FLASH_QW_COUNT] =
{
  0x12345678U, 0x87654321U, 0xABCDEF01U, 0x10FEDCBAU
};

/* Expected contents of the hdp_area buffer before protection */
static const uint32_t HDPExpectedData[FLASH_QW_COUNT] =
{
  0x11111111U, 0x22222222U, 0x33333333U, 0x44444444U
};

/* Expected contents of the hdpext_area buffer before protection */
static const uint32_t HDPExtExpectedData[FLASH_QW_COUNT] =
{
  0xAAAA5555U, 0xBBBB6666U, 0xCCCC7777U, 0xDDDD8888U
};

/* Expected contents of hidden buffers after HDP activation */
static const uint32_t ZeroExpectedData[FLASH_QW_COUNT] = {0U};


/* Private function prototypes -----------------------------------------------*/
static hal_status_t CompareData(const uint32_t data[FLASH_QW_COUNT],
                                const uint32_t expected[FLASH_QW_COUNT]);
static hal_status_t ActivateHDPLevel(hal_sbs_hdp_level_value_t level);
static uint32_t SumNoHDP(uint32_t a, uint32_t b);
static uint32_t SumHDPExt(uint32_t a, uint32_t b);
static uint32_t SumHDP(uint32_t a, uint32_t b);

/** ########## Step 1 ##########
  * The init of the Flash instance is triggered by the applicative code.
  */
app_status_t app_init(void)
{
  app_status_t return_status = EXEC_STATUS_ERROR;

  pFLASH = mx_example_flash_init();
  if (pFLASH == NULL)
  {
    goto _app_init_exit;
  }

  PRINTF("[INFO] Step 1: Device initialization COMPLETED and the Flash access is unlocked.\n");
  return_status = EXEC_STATUS_INIT_OK;

_app_init_exit:
  return return_status;
}

app_status_t app_process(void)
{
  app_status_t return_status = EXEC_STATUS_ERROR;
  uint32_t result;

  /** ########## Step 2 ##########
    * Verify data and function accessibility before protection.
    * At Level 1:
    * - all three data areas must be readable
    * - all three reference functions must be executable
    */
  result = SumNoHDP(1, 1);
  result += SumHDP(1, 1);
  result += SumHDPExt(1, 1);

  if (result != 6U)
  {
    goto _app_process_exit;
  }

  if (CompareData(HDPDataBuffer, HDPExpectedData) != HAL_OK)
  {
    goto _app_process_exit;
  }

  if (CompareData(HDPExtDataBuffer, HDPExtExpectedData) != HAL_OK)
  {
    goto _app_process_exit;
  }

  if (CompareData(NoHDPDataBuffer, NoHDPExpectedData) != HAL_OK)
  {
    goto _app_process_exit;
  }

  PRINTF("[INFO] Step 2: Verification before protection COMPLETED.\n");

  /** ########## Step 3 ##########
    * Activate Hide Protection Level 2.
    * After this transition:
    * - hdp_area becomes hidden
    * - hdpext_area remains visible
    * - non_hdp_area remains visible
    */
  if (ActivateHDPLevel(HAL_SBS_HDP_LEVEL_2) != HAL_OK)
  {
    goto _app_process_exit;
  }
  PRINTF("[INFO] Step 3: Activation HDP at Level 2 PASSED.\n");

  /** ########## Step 4 ##########
    * Verify data visibility and code accessibility after HDP Level 2.
    * Expected behavior:
    * - function in non_hdp_area_code remains executable
    * - function in hdpext_area_code remains executable
    * - function in hdp_area_code must no longer be called here, otherwise a BUS ERROR
    *   could occur if the execution fetch becomes inaccessible
    * For data:
    * - hdp_area data must now read back as zero
    * - hdpext_area data must still match the original reference buffer
    * - non_hdp_area data must still match the original reference buffer
    */
  result += SumNoHDP(1, 1);
  result += SumHDPExt(1, 1);

  if (result != 10U)
  {
    goto _app_process_exit;
  }

  if (CompareData(HDPDataBuffer, ZeroExpectedData) != HAL_OK)
  {
    goto _app_process_exit;
  }

  if (CompareData(HDPExtDataBuffer, HDPExtExpectedData) != HAL_OK)
  {
    goto _app_process_exit;
  }

  if (CompareData(NoHDPDataBuffer, NoHDPExpectedData) != HAL_OK)
  {
    goto _app_process_exit;
  }

  PRINTF("[INFO] Step 4: Verification data and functions accessibility after protection Level 2 PASSED.\n");

  /** ########## Step 5 ##########
    * Configure and activate the extended HDP area.
    */
  if (HAL_FLASH_ITF_Unlock(HAL_FLASH) != HAL_OK)
  {
    return EXEC_STATUS_ERROR;
  }

  if (HAL_FLASH_ITF_SetHDPExtArea(HAL_FLASH, HAL_FLASH_BANK_1, HDPEXT_PAGE_COUNT) != HAL_OK)
  {
    goto _app_process_exit;
  }

  if (HAL_FLASH_ITF_Lock(HAL_FLASH) != HAL_OK)
  {
    return EXEC_STATUS_ERROR;
  }

  if (ActivateHDPLevel(HAL_SBS_HDP_LEVEL_3) != HAL_OK)
  {
    goto _app_process_exit;
  }
  PRINTF("[INFO] Step 5: Activation extended HDP at Level 3 PASSED.\n");

  /** ########## Step 6 ##########
    * Verify data visibility and code accessibility after HDP Level 3.
    *
    * Expected behavior:
    * - only the function in non_hdp_area_code remains executable
    * - functions in hdp_area_code and hdpext_area_code must no longer be called here
    * - hdp_area data must read back as zero
    * - hdpext_area data must now also read back as zero
    * - non_hdp_area data must still match the reference buffer
    */
  result += SumNoHDP(1, 1);

  if (result != 12U)
  {
    goto _app_process_exit;
  }

  if (CompareData(HDPDataBuffer, ZeroExpectedData) != HAL_OK)
  {
    goto _app_process_exit;
  }

  if (CompareData(HDPExtDataBuffer, ZeroExpectedData) != HAL_OK)
  {
    goto _app_process_exit;
  }

  if (CompareData(NoHDPDataBuffer, NoHDPExpectedData) != HAL_OK)
  {
    goto _app_process_exit;
  }

  PRINTF("[INFO] Step 6: Verification data and functions accessibility after protection at Level 3 PASSED.\n");

  return_status = EXEC_STATUS_OK;

_app_process_exit:
  return return_status;
} /* end app_process */


/** ########## Step 7 ##########
  * lock the FLASH control register access and deinitializes the FLASH instance.
  */
app_status_t app_deinit(void)
{
  mx_example_flash_deinit();
  PRINTF("[INFO] Step 7: Device de-init COMPLETED.\n");

  return EXEC_STATUS_OK;
}

static hal_status_t ActivateHDPLevel(hal_sbs_hdp_level_value_t level)
{
  hal_sbs_hdp_level_value_t current_level;
  hal_sbs_hdp_level_value_t previous_level;

  current_level = HAL_SBS_GetHDPLevelValue();
  if (level == HAL_SBS_HDP_LEVEL_2)
  {
    previous_level = HAL_SBS_HDP_LEVEL_1;
  }
  else
  {
    previous_level = HAL_SBS_HDP_LEVEL_2;
  }

  if (current_level == previous_level)
  {
    if (HAL_SBS_SetHDPLevelValue(level) != HAL_OK)
    {
      return HAL_ERROR;
    }

    current_level = HAL_SBS_GetHDPLevelValue();
    if (current_level != level)
    {
      return HAL_ERROR;
    }
  }
  return HAL_OK;
}

static hal_status_t CompareData(const uint32_t data[FLASH_QW_COUNT],
                                const uint32_t expected[FLASH_QW_COUNT])
{
  uint32_t index;

  for (index = 0U; index < FLASH_QW_COUNT; index++)
  {
    if (data[index] != expected[index])
    {
      return HAL_ERROR;
    }
  }

  return HAL_OK;
}

/**
  * Reference function placed in non_hdp_area_code section.
  * Expected behavior:
  * - executable at Level 1
  * - executable at Level 2
  * - executable at Level 3
  */
__attribute__((section("non_hdp_area_code")))
static uint32_t SumNoHDP(uint32_t a, uint32_t b)
{
  return a + b;
}

/**
  * Reference function placed in hdp_area_code section.
  * Expected behavior:
  * - executable at Level 1
  * - must not be executed from Level 2 onward
  */
__attribute__((section("hdp_area_code")))
static uint32_t SumHDP(uint32_t a, uint32_t b)
{
  return a + b;
}

/**
  * Reference function placed in hdpext_area_code section.
  * Expected behavior:
  * - executable at Level 1
  * - executable at Level 2
  * - must not be executed at Level 3
  */
__attribute__((section("hdpext_area_code")))
static uint32_t SumHDPExt(uint32_t a, uint32_t b)
{
  return a + b;
}
