/**
  ******************************************************************************
  * file           : mx_is25lp032d.h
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
/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef MX_IS25LP032D_H
#define MX_IS25LP032D_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "is25lp032d.h"
#include "mx_hal_def.h"

/* Exported macro ------------------------------------------------------------*/
/* Part Config ID */
#define IS25LP032D_0                              0
/* No label has been defined for this part driver instance,
 * so no alias is generated for IS25LP032D_0 or mx_is25lp032d_0_getobject(). */

/* Resource bindings */
#define IS25LP032D_0_BASE_ADDR         XSPI1_BASE
#define IS25LP032D_0_XSPI_GETHANDLE    mx_xspi1_gethandle
 
 

/* Functions to retrieve the part object */
is25lp032d_obj_t *mx_is25lp032d_0_getobject(void);
 
 

#ifdef __cplusplus
}
#endif

#endif /* MX_IS25LP032D_H */
