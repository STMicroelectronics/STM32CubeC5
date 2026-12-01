/**
  ******************************************************************************
  * file           : example.c
  * brief          : SPI accelerometer communication in polling mode.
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

/* Private typedef -----------------------------------------------------------*/

/* Private define ------------------------------------------------------------*/
/* This example targets the LSM6DSL Click board. */
#define ACCEL_ID                     0x6AU
#define ACCEL_CMD_CTRL1_ODR          0xFCU

/* LSM6DSL SPI commands and registers; the board-specific SPI setup is generated. */
#define ACCEL_CMD_WHO_AM_I           0x8FU
#define ACCEL_CMD_STATUS             0x9EU
#define ACCEL_CMD_GET_X_Y_Z          0xA8U
#define ACCEL_REG_CTRL1              0x10U

/* Accelerometer status values. */
#define ACCEL_STATUS_NEW_DATA        0x01U

/* Communication and data conversion parameters. */
#define ACCEL_LONG_TIMEOUT           1000U
#define ACCEL_FS200_TO_MG            6.1F
#define ACCEL_DATA_X_Y_Z_SIZE        3U
#define ACCEL_DATA_X_POS             0U
#define ACCEL_DATA_Y_POS             1U
#define ACCEL_DATA_Z_POS             2U
#define ACCEL_COMMAND_SIZE           2U
#define ACCEL_DATA_TRANSFER_SIZE     7U

/* Private variables ---------------------------------------------------------*/
hal_spi_handle_t *pSPI; /* Pointer referencing the SPI handle from the generated code */

/* These variables are global to make the sensor state visible in a debugger. */
uint8_t AccelDevId; /* Device ID read from the sensor */
uint8_t AccelStatus; /* Status register value */
int16_t AccelRawData[ACCEL_DATA_X_Y_Z_SIZE]; /* Raw acceleration data */
float AccelDataMg[ACCEL_DATA_X_Y_Z_SIZE]; /* Acceleration in mg */
uint8_t OdrConfigured; /* Output data rate configuration status */

/* Private functions prototype -----------------------------------------------*/
static app_status_t HandleTransferError(hal_status_t hal_status, uint32_t spi_error_code);

/** ########## Step 1 ##########
  * Initialize the SPI controller and verify the accelerometer identity.
  */
app_status_t app_init(void)
{
  hal_status_t hal_status;
  uint32_t spi_error_code;
  uint8_t tx_buffer[ACCEL_COMMAND_SIZE] = {ACCEL_CMD_WHO_AM_I, 0U};  /* Buffer used for transmission */
  uint8_t rx_buffer[ACCEL_COMMAND_SIZE] = {0U, 0U};  /* Buffer used for reception */
  app_status_t return_status = EXEC_STATUS_ERROR;

  pSPI = mx_example_spi_init();
  if (pSPI != NULL)
  {
    hal_status = HAL_SPI_TransmitReceive(pSPI, tx_buffer, rx_buffer, ACCEL_COMMAND_SIZE, ACCEL_LONG_TIMEOUT);
    if (hal_status != HAL_OK)
    {
      spi_error_code = HAL_SPI_GetLastErrorCodes(pSPI);
      return HandleTransferError(hal_status, spi_error_code);
    }

    AccelDevId = rx_buffer[1];
    if (AccelDevId == ACCEL_ID)
    {
      PRINTF("[INFO] Step 1: SPI and accelerometer initialization COMPLETED.\n");
      OdrConfigured = 0U;
      return_status = EXEC_STATUS_INIT_OK;
    }
    else
    {
      PRINTF("[ERROR] Accelerometer WHO_AM_I mismatch: received 0x%02" PRIx8 ", expected 0x%02" PRIx8 ".\n",
             AccelDevId, ACCEL_ID);
    }
  }
  else
  {
    PRINTF("[ERROR] Step 1: Device initialization ERROR.\n");
    return_status = EXEC_STATUS_ERROR;
  }

  return return_status;
} /* end app_init */


app_status_t app_process(void)
{
  hal_status_t hal_status;
  uint32_t spi_error_code;
  app_status_t return_status = EXEC_STATUS_ERROR;
  uint8_t tx_buffer[ACCEL_DATA_TRANSFER_SIZE] = {0U};
  uint8_t rx_buffer[ACCEL_DATA_TRANSFER_SIZE] = {0U};

  /** ########## Step 2 ##########
    * Configure the accelerometer output data rate using a polling transfer.
    */
  if (OdrConfigured == 0U)
  {
    tx_buffer[0] = ACCEL_REG_CTRL1;
    tx_buffer[1] = ACCEL_CMD_CTRL1_ODR;

    hal_status = HAL_SPI_TransmitReceive(pSPI, tx_buffer, rx_buffer, ACCEL_COMMAND_SIZE, ACCEL_LONG_TIMEOUT);
    if (hal_status != HAL_OK)
    {
      spi_error_code = HAL_SPI_GetLastErrorCodes(pSPI);
      return HandleTransferError(hal_status, spi_error_code);
    }
    OdrConfigured = 1U;

    PRINTF("[INFO] Step 2: Accelerometer output data rate configured.\n");
  }

  /** ########## Step 3 ##########
    * Send a read-status command and retrieve the accelerometer status.
    */
  tx_buffer[0] = ACCEL_CMD_STATUS;
  tx_buffer[1] = 0U;

  hal_status = HAL_SPI_TransmitReceive(pSPI, tx_buffer, rx_buffer, ACCEL_COMMAND_SIZE, ACCEL_LONG_TIMEOUT);
  if (hal_status != HAL_OK)
  {
    spi_error_code = HAL_SPI_GetLastErrorCodes(pSPI);
    return HandleTransferError(hal_status, spi_error_code);
  }

  /* The second received byte contains the value read from the STATUS register. */
  AccelStatus = rx_buffer[1];

  PRINTF("[INFO] Step 3: Accelerometer status read COMPLETED.\n");

  /* If no new X/Y/Z sample is ready; finish this polling cycle without reading data. */
  if ((AccelStatus & ACCEL_STATUS_NEW_DATA) == 0U)
  {
    return EXEC_STATUS_OK;
  }

  /** ########## Step 4 ##########
    * Retrieve and convert the X, Y, and Z output values when new data is available.
    */
  tx_buffer[0] = ACCEL_CMD_GET_X_Y_Z;

  hal_status = HAL_SPI_TransmitReceive(pSPI, tx_buffer, rx_buffer, ACCEL_DATA_TRANSFER_SIZE, ACCEL_LONG_TIMEOUT);
  if (hal_status != HAL_OK)
  {
    spi_error_code = HAL_SPI_GetLastErrorCodes(pSPI);
    return HandleTransferError(hal_status, spi_error_code);
  }
  PRINTF("[INFO] Step 4: ----------Accelerometer measurement ------------------\n");
  /* The command response is rx_buffer[0]; the sample bytes are little-endian X, Y, and Z pairs. */
  AccelRawData[ACCEL_DATA_X_POS] = (int16_t)(((uint16_t)rx_buffer[2U] << 8U) | rx_buffer[1U]);
  AccelRawData[ACCEL_DATA_Y_POS] = (int16_t)(((uint16_t)rx_buffer[4U] << 8U) | rx_buffer[3U]);
  AccelRawData[ACCEL_DATA_Z_POS] = (int16_t)(((uint16_t)rx_buffer[6U] << 8U) | rx_buffer[5U]);

  AccelDataMg[ACCEL_DATA_X_POS] = (float)AccelRawData[ACCEL_DATA_X_POS] * ACCEL_FS200_TO_MG;
  AccelDataMg[ACCEL_DATA_Y_POS] = (float)AccelRawData[ACCEL_DATA_Y_POS] * ACCEL_FS200_TO_MG;
  AccelDataMg[ACCEL_DATA_Z_POS] = (float)AccelRawData[ACCEL_DATA_Z_POS] * ACCEL_FS200_TO_MG;

  PRINTF("[INFO] Step 4: Raw X = %" PRId16 ", Raw Y = %" PRId16 ", Raw Z = %" PRId16 ".\n",
         AccelRawData[ACCEL_DATA_X_POS], AccelRawData[ACCEL_DATA_Y_POS], AccelRawData[ACCEL_DATA_Z_POS]);
  PRINTF("[INFO] Step 4: Accelerometer X/Y/Z data read and converted.\n");


  return_status = EXEC_STATUS_OK;
  return return_status;
} /* end app_process */


/** De-initializes the SPI before leaving the scenario.
  */
app_status_t app_deinit(void)
{
  mx_example_spi_deinit();

  return EXEC_STATUS_OK;
} /* end app_deinit */


/** brief:  Handle an SPI polling transfer error.
  * param hal_status:  HAL status returned by the HAL.
  * param spi_error_code:  SPI error code reported by the HAL.
  * retval: example status
  */
static app_status_t HandleTransferError(hal_status_t hal_status, uint32_t spi_error_code)
{
  PRINTF("[ERROR] Controller - Communication ERROR: hal_status = %" PRIu32 ", \
  HAL_SPI_GetLastErrorCodes = %" PRIu32 ".\n", (uint32_t)hal_status, spi_error_code);

  /* Take the time to check the setup before restarting the communication */
  HAL_Delay(1000U);

  return EXEC_STATUS_ERROR;
} /* end HandleTransferError */
