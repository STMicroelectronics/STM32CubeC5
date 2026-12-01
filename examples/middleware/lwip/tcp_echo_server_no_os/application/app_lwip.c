/**
  ******************************************************************************
  * file           : app_lwip.c
  * brief          : This file provides No_OS LwIP initialization and service code.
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
#include "app_lwip.h"
#include "app_config.h"
#include "mx_lwip.h"
#include "lwip/dhcp.h"
#include "lwip/dns.h"
#include "lwip/etharp.h"
#include "lwip/init.h"
#include "lwip/ip4_addr.h"
#include "lwip/timeouts.h"
#include "netif/ethernet.h"

/* Private variables ---------------------------------------------------------*/
static struct netif Netif1;
static bool AppLwipIpReady;
static bool AppLwipLinkUp;
#if defined(LWIP_DHCP) && (LWIP_DHCP == 1)
static bool AppLwipDhcpEnabled;
static uint32_t AppLwipDhcpStartTick;
#endif /* defined(LWIP_DHCP) && (LWIP_DHCP == 1) */

/**
  * @brief  Apply the configured manual IPv4 address to the network interface.
  * @retval true The address, netmask, and gateway strings are valid and applied.
  * @retval false At least one configured IPv4 string is invalid.
  * @note   The manual address also informs the DHCP server when DHCP support is
  *         enabled and updates the DNS server when DNS support is enabled.
  */
static bool AppLwipSetManualIPv4Addr(void)
{
  ip4_addr_t ipaddr;
  ip4_addr_t netmask;
  ip4_addr_t gateway;
#if defined(LWIP_DNS) && (LWIP_DNS == 1)
  ip_addr_t ip_addr_dns;
#endif /* defined(LWIP_DNS) && (LWIP_DNS == 1) */

  if ((ip4addr_aton(APP_LWIP_MANUAL_IP_ADDR, &ipaddr) == 0)
      || (ip4addr_aton(APP_LWIP_MANUAL_NETMASK, &netmask) == 0)
      || (ip4addr_aton(APP_LWIP_MANUAL_GW_ADDR, &gateway) == 0))
  {
    return false;
  }

  netif_set_addr(&Netif1, &ipaddr, &netmask, &gateway);

#if defined(LWIP_DNS) && (LWIP_DNS == 1)
  if (ipaddr_aton(APP_LWIP_MANUAL_DNS_ADDR, &ip_addr_dns) != 0)
  {
    dns_setserver(0, &ip_addr_dns);
  }
#endif /* defined(LWIP_DNS) && (LWIP_DNS == 1) */

#if defined(LWIP_DHCP) && (LWIP_DHCP == 1)
  (void)dhcp_inform(&Netif1);
#endif /* defined(LWIP_DHCP) && (LWIP_DHCP == 1) */

  return true;
}

/**
  * @brief  Initialize LwIP and register the generated Ethernet interface.
  * @retval EXEC_STATUS_OK The stack and network interface are ready for service.
  * @retval EXEC_STATUS_ERROR Stack, interface, or manual address setup fails.
  * @note   DHCP-capable builds initially register an unspecified IPv4 address.
  *         Address negotiation starts after the service function detects link.
  */
app_status_t app_lwip_init(void)
{
  ip4_addr_t ipaddr;
  ip4_addr_t netmask;
  ip4_addr_t gateway;

  lwip_init();

  if (mx_lwip_init() != ERR_OK)
  {
    return EXEC_STATUS_ERROR;
  }

  IP4_ADDR(&ipaddr, 0U, 0U, 0U, 0U);
  IP4_ADDR(&netmask, 0U, 0U, 0U, 0U);
  IP4_ADDR(&gateway, 0U, 0U, 0U, 0U);

  AppLwipIpReady = false;
#if defined(LWIP_DHCP) && (LWIP_DHCP == 1)
  AppLwipLinkUp = false;
  AppLwipDhcpEnabled = false;
  AppLwipDhcpStartTick = 0U;
#endif /* defined(LWIP_DHCP) && (LWIP_DHCP == 1) */

  if (netif_add(&Netif1, &ipaddr, &netmask, &gateway,
                mx_lwip_get_interface_context_1(), mx_lwip_init_interface_1,
                ethernet_input) == NULL)
  {
    (void)mx_lwip_deinit();
    return EXEC_STATUS_ERROR;
  }

  netif_set_default(&Netif1);
  netif_set_up(&Netif1);

#if !(defined(LWIP_DHCP) && (LWIP_DHCP == 1))
  if (AppLwipSetManualIPv4Addr() == false)
  {
    netif_remove(&Netif1);
    (void)mx_lwip_deinit();
    return EXEC_STATUS_ERROR;
  }

  AppLwipIpReady = true;
  PRINTF("[INFO] AppLwIP - IP addr: %s\n", ip4addr_ntoa(netif_ip4_addr(&Netif1)));
#endif /* !(defined(LWIP_DHCP) && (LWIP_DHCP == 1)) */

  return EXEC_STATUS_OK;
}

/**
  * @brief  Process Ethernet work, LwIP timers, link changes, and IPv4 setup.
  * @note   Call this function frequently from the single No_OS owner context.
  *         It starts DHCP on link-up, stops DHCP on link-down, and applies the
  *         configured manual address when negotiation exceeds its timeout.
  * @warning Do not call this function from an interrupt because LwIP raw API
  *          callbacks and Ethernet packet processing share the main context.
  */
void app_lwip_service(void)
{
  bool link_up;

  lwip_eth_interface_service();
  sys_check_timeouts();

  link_up = netif_is_link_up(&Netif1);

#if defined(LWIP_DHCP) && (LWIP_DHCP == 1)
  if (link_up != AppLwipLinkUp)
  {
    AppLwipLinkUp = link_up;

    if (link_up)
    {
      AppLwipIpReady = false;

      if (dhcp_start(&Netif1) == ERR_OK)
      {
        AppLwipDhcpEnabled = true;
        AppLwipDhcpStartTick = HAL_GetTick();
        PRINTF("[INFO] AppLwIP - Ethernet link up, DHCP start\r\n");
      }
      else
      {
        AppLwipDhcpEnabled = false;
        PRINTF("[ERROR] AppLwIP - DHCP start failed\r\n");
      }
    }
    else
    {
      if (AppLwipDhcpEnabled)
      {
        (void)dhcp_stop(&Netif1);
      }

      AppLwipDhcpEnabled = false;
      AppLwipDhcpStartTick = 0U;
      AppLwipIpReady = false;
      PRINTF("[INFO] AppLwIP - Ethernet link down, DHCP stop\r\n");
    }
  }

  if (AppLwipDhcpEnabled && (AppLwipIpReady == false))
  {
    if (dhcp_supplied_address(&Netif1) != 0)
    {
      AppLwipIpReady = true;
      PRINTF("[INFO] AppLwIP - DHCP IPv4: %s\r\n",
             ip4addr_ntoa(netif_ip4_addr(&Netif1)));
    }
    else if ((uint32_t)(HAL_GetTick() - AppLwipDhcpStartTick)
             >= APP_LWIP_DHCP_TIMEOUT_MS)
    {
      (void)dhcp_stop(&Netif1);
      AppLwipDhcpEnabled = false;

      if (AppLwipSetManualIPv4Addr())
      {
        AppLwipIpReady = true;
        PRINTF("[INFO] AppLwIP - DHCP timeout, manual IPv4: %s\r\n",
               ip4addr_ntoa(netif_ip4_addr(&Netif1)));
      }
      else
      {
        PRINTF("[ERROR] AppLwIP - Manual IPv4 configuration failed\r\n");
      }
    }
  }
#else
  AppLwipLinkUp = link_up;
  (void)AppLwipLinkUp;
#endif /* defined(LWIP_DHCP) && (LWIP_DHCP == 1) */
}

/**
  * @brief  Report whether the interface has a usable IPv4 address.
  * @retval true DHCP or manual IPv4 configuration has completed.
  * @retval false The interface is unconfigured or its link is down.
  */
bool app_lwip_is_ip_ready(void)
{
  return AppLwipIpReady;
}

/**
  * @brief  Stop address configuration and release the LwIP Ethernet interface.
  * @retval EXEC_STATUS_OK The generated LwIP interface deinitializes normally.
  * @retval EXEC_STATUS_ERROR The generated interface deinitialization fails.
  * @note   The function clears all application link and address state so a
  *         later initialization starts from an unconfigured interface.
  */
app_status_t app_lwip_deinit(void)
{
#if defined(LWIP_DHCP) && (LWIP_DHCP == 1)
  if (AppLwipDhcpEnabled)
  {
    (void)dhcp_stop(&Netif1);
  }
#endif /* defined(LWIP_DHCP) && (LWIP_DHCP == 1) */

  netif_set_down(&Netif1);
  netif_remove(&Netif1);

  AppLwipIpReady = false;
#if defined(LWIP_DHCP) && (LWIP_DHCP == 1)
  AppLwipLinkUp = false;
  AppLwipDhcpEnabled = false;
  AppLwipDhcpStartTick = 0U;
#endif /* defined(LWIP_DHCP) && (LWIP_DHCP == 1) */

  return (mx_lwip_deinit() == ERR_OK) ? EXEC_STATUS_OK : EXEC_STATUS_ERROR;
}
