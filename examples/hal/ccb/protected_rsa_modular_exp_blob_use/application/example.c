/**
  ******************************************************************************
  * file           : example.c
  * brief          : This example describes how to compute RSA modular exponentiation.
  *                  The Derived Hardware Unique Key (DHUK) is used as wrapping key to
  *                  create RSA blob key. Then the RSA modular exponentiation is
  *                  computed and verified with the expected result.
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
#include <string.h>
#include "input_vectors.h"
/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
hal_ccb_handle_t *pCCB;  /* pointer referencing the CCB handle from the generated code */

hal_ccb_rsa_param_t RSAparam;
hal_ccb_rsa_clear_key_t RSAKey;
hal_ccb_rsa_key_blob_t RSAKeyBlob;

/* Output buffers */
uint32_t IV_Buffer[4] = {0};
uint32_t TAG_Buffer[4] = {0};
uint32_t phi_encrypted_4096[128]        = {0};
uint32_t exponent_encrypted_4096[128]   = {0};
uint8_t rsa_result_4096[512]            = {0};
uint8_t ccb_pool_buffer[1536]   = {0};
/* Private functions prototype -----------------------------------------------*/

/** ########## Step 1 ##########
  * The applicative code initializes the CCB instance.
  */
app_status_t app_init(void)
{
  app_status_t return_status;

  /* Initialize the CCB instance */
  pCCB = mx_example_ccb_init();

  if (pCCB != NULL)
  {
    PRINTF("[INFO] Step 1: Device initialization COMPLETED.\n");
    return_status = EXEC_STATUS_INIT_OK;
  }
  else
  {
    PRINTF("[ERROR] Step 1: Device initialization ERROR.\n");
    return_status = EXEC_STATUS_ERROR;
  }

  return return_status;
}


/** ########## Step 2 ##########
  *  Creates a protected RSA private key blob using Hardware key as wrapping key,
  *  computes modular exponentiation, then verifies the expected result.
  */
app_status_t app_process(void)
{
  app_status_t return_status = EXEC_STATUS_ERROR;

  /*
   * 2.1 Create protected RSA private key blob with hardware key
   */
  RSAKey.p_exp                            = RSA4096_exp_P;
  RSAKey.p_phi                            = RSA4096_phi_P;
  RSAparam.exp_size_byte                  = RSA4096_exp_length;
  RSAparam.modulus_size_byte              = RSA4096_mod_length;
  RSAparam.p_mod                          = RSA4096_mod;
  RSAparam.rsa_pool_buffer.p_buff         = ccb_pool_buffer;
  RSAparam.rsa_pool_buffer.buff_size_byte = HAL_CCB_RSA_CALC_BUFFER_SIZE(RSA4096_mod_length);
  RSAKeyBlob.p_iv                         = IV_Buffer;
  RSAKeyBlob.p_tag                        = TAG_Buffer;
  RSAKeyBlob.p_wrapped_exp                = exponent_encrypted_4096;
  RSAKeyBlob.p_wrapped_phi                = phi_encrypted_4096;

  if (HAL_CCB_RSA_HW_WrapPrivateKey(pCCB, &RSAparam, &RSAKey, HAL_CCB_KEY_HW, &RSAKeyBlob) != HAL_OK)
  {
    goto _app_process_exit;
  }

  PRINTF("[INFO] Step 2.1: RSA private key wrapping with hardware key COMPLETED.\n");

  /*
   * 2.2 Run RSA modular exponentiation using the protected private key blob
   */
  if (HAL_CCB_RSA_HW_ComputeModularExp(pCCB, &RSAparam, HAL_CCB_KEY_HW, &RSAKeyBlob,
                                       RSA4096_exp_Base, rsa_result_4096) != HAL_OK)
  {
    goto _app_process_exit;
  }

  PRINTF("[INFO] Step 2.2: RSA modular exponentiation COMPLETED.\n");

  /*
   * 2.3 Verify RSA modular exponentiation result
   */
  if (memcmp(rsa_result_4096, check_data_out_4096, RSA4096_mod_length) != 0)
  {
    goto _app_process_exit;
  }

  PRINTF("[INFO] Step 2.3: RSA modular exponentiation verification COMPLETED.\n");

  return_status = EXEC_STATUS_OK;

_app_process_exit:
  return return_status;
}


/** ########## Step 3 ##########
  * Deinitializes the CCB instance before leaving the scenario.
  */
app_status_t app_deinit(void)
{
  /* Deinitialize the CCB instance */
  mx_example_ccb_deinit();

  PRINTF("[INFO] Step 3: de-init.\n");

  return EXEC_STATUS_OK;
}
