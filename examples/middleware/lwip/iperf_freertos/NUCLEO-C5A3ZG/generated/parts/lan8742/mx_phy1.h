/**
  ******************************************************************************
  * file           : mx_phy.h
  * brief          : generic ethernet PHY interface.
  ******************************************************************************
  * attention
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
/* Define to prevent recursive inclusion -------------------------------------*/

#ifndef __MX_PHY1_H
#define __MX_PHY1_H

/* Includes ------------------------------------------------------------------*/
#include "mx_lan8742.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/* Exported types ------------------------------------------------------------*/
/* Exported constants --------------------------------------------------------*/
/* Exported macros -----------------------------------------------------------*/
/* Exported functions ------------------------------------------------------- */

/**
 * @brief Initialize the PHY1 hardware.
 * @retval MX_PHY_STATUS_OK on success, MX_PHY_STATUS_ERROR otherwise.
 */
mx_phy_status_t mx_phy1_init(void);

/**
 * @brief De-initialize the PHY1 hardware.
 * @retval MX_PHY_STATUS_OK on success, MX_PHY_STATUS_ERROR otherwise.
 */
mx_phy_status_t mx_phy1_deinit(void);

/**
 * @brief Enable default PHY1 interrupt sources used by link mode monitoring.
 * @retval MX_PHY_STATUS_OK on success, MX_PHY_STATUS_ERROR otherwise.
 */
mx_phy_status_t mx_phy1_enable_it(void);

/**
 * @brief Configure PHY1 interrupt sources.
 * @param it_sources Interrupt sources bitmask to configure.
 * @retval MX_PHY_STATUS_OK on success, MX_PHY_STATUS_ERROR otherwise.
 */
mx_phy_status_t mx_phy1_set_it_sources(lan8742_it_sources_t it_sources);

/**
 * @brief Disable default PHY1 interrupt sources used by link mode monitoring.
 * @retval MX_PHY_STATUS_OK on success, MX_PHY_STATUS_ERROR otherwise.
 */
mx_phy_status_t mx_phy1_disable_it(void);

/**
 * @brief Get configured PHY1 interrupt sources.
 * @param p_it_sources Pointer to the interrupt sources bitmask.
 * @retval MX_PHY_STATUS_OK on success, MX_PHY_STATUS_ERROR otherwise.
 */
mx_phy_status_t mx_phy1_get_it_sources(lan8742_it_sources_t *p_it_sources);

/**
 * @brief Clear PHY1 interrupt flags used by link mode monitoring.
 * @retval MX_PHY_STATUS_OK on success, MX_PHY_STATUS_ERROR otherwise.
 */
mx_phy_status_t mx_phy1_clear_it(void);

#if defined (LAN8742_CALLBACKS) && (LAN8742_CALLBACKS == 1)
/**
 * @brief Register a PHY1 event callback for EXTI-driven interrupt handling.
 * @param cb Event callback function.
 * @param arg Optional callback argument.
 * @retval MX_PHY_STATUS_OK on success, MX_PHY_STATUS_ERROR otherwise.
 */
mx_phy_status_t mx_phy1_register_event_callback(lan8742_callback_t cb, void *arg);
#endif /* LAN8742_CALLBACKS */

/**
 * @brief Get the PHY1 interface structure.
 * @retval Pointer to the mx_phy_interface_t structure for PHY1.
 */
mx_phy_interface_t* mx_phy1_get_interface(void);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* __MX_PHY1_H */
