/**
  ******************************************************************************
  * file           : mx_is25lp032d.c
  * brief          : Code generation for the IS25LP032D part driver.
  ******************************************************************************
  * attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the is25lp032d_license.md file
  * in the same directory as the generated code.
  * If no is25lp032d_license.md file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* Includes ------------------------------------------------------------------*/
#include "mx_is25lp032d.h"

static is25lp032d_obj_t is25lp032d_0_obj;

/**
  * @brief initialize the IO layer.
  * @param  pio      pointer to the part IO structure.
  * @retval error status.
  */
int32_t is25lp032d_io_init(is25lp032d_io_t *pio)
{
  /* Part Status */
  int ret = 0;

  switch (pio->id)
  {
    case IS25LP032D_0:
      pio->phxspi              = IS25LP032D_0_XSPI_GETHANDLE();
      pio->memory_base_address = IS25LP032D_0_BASE_ADDR;
      break;
 
 
    default:
      /* Error -- Unknown ID */
      ret = -1;
      break;
  }

  return ret;
}

/**
  * @brief Function to retrieve the Part object 0.
  * @retval part object.
  */
is25lp032d_obj_t *mx_is25lp032d_0_getobject(void)
{
  return &is25lp032d_0_obj;
}
 
 
