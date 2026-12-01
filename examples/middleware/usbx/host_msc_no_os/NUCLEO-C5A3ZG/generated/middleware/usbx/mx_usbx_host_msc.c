/**
  ******************************************************************************
  * @file    mx_usbx_host_msc.c
  * @brief   USBX Host MSC applicative source file
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025-2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the mx_usbx_license.md file
  * in the same directory as the generated code.
  * If no mx_usbx_license.md file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include "mx_usbx_host_msc.h"
/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
UCHAR media_buffer[4096];
extern UX_HOST_CLASS_STORAGE_MEDIA *storage_media;
FX_MEDIA media;
UINT is_media_opened = 0;
 UINT msc_already_processed = 0;
/* Private function prototypes -----------------------------------------------*/

/**
  * @brief  Function implementing usbh_msc_process.
  * @param  none
  * @retval none
  */
UINT usbh_msc_process(VOID)
{
  UINT status = UX_BUSY;


  /* Check if storage media instance is available (Device connected) */
  if (storage_media)
  {
    /* Protect standalone polling execution against re-entry corruption */
    if (is_media_opened == 0 && msc_already_processed == 0)
    {
      /* CRITICAL FIX FOR HOT-SWAP: Always clear the previous partition offset before the first attempt */
      media.fx_media_reserved_for_user = 0;

      /* 1. First attempt to open the file system at absolute Sector 0 */
      status = fx_media_open(&media,
                             "USB_DISK",
                             _ux_host_class_storage_driver_entry,
                             storage_media,
                             media_buffer,
                             sizeof(media_buffer));

      /* 2. Automatic MBR partition alignment fallback layer */
      if (status != FX_SUCCESS)
      {
        ULONG partition_start_sector = 0;
        ULONG partition_size_sectors = 0;

        /* Decode Master Boot Record (MBR) loaded into the sector buffer during the first try */
        _fx_partition_offset_calculate(media_buffer, 0, &partition_start_sector, &partition_size_sectors);

        if (partition_start_sector > 0)
        {
          /* Update partition start offset parameter monitored by standalone USBX storage driver code */
          media.fx_media_reserved_for_user = partition_start_sector;

          /* Second open attempt using the safely configured storage_media structure */
          status = fx_media_open(&media, "USB_DISK", _ux_host_class_storage_driver_entry, storage_media, media_buffer, sizeof(media_buffer));
        }
      }

      /* 3. Perform sequential read/write application file operations upon successful mount */
      if (status == FX_SUCCESS)
      {
        is_media_opened = 1;
        USBH_USRLOG("\n*** Start Files operations ***\n");

        /* Check application file creation logic */
        if (App_File_Create(&media) == UX_SUCCESS)
        {
          USBH_USRLOG("File TEST.TXT Created \n");

          USBH_USRLOG("Write Process ...... \n");
          if (App_File_Write(&media) == UX_SUCCESS)
          {
            USBH_USRLOG("Write Process Success \n");

            USBH_USRLOG("Read Process  ...... \n");
            if (App_File_Read(&media) == UX_SUCCESS)
            {
              USBH_USRLOG("Read Process Success  \n");
              USBH_USRLOG("File Closed \n");
              USBH_USRLOG("*** End Files operations ***\n");
            }
            else {
              USBH_ERRLOG("!! Read Process Fail !! \n");
            }
          }
          else {
            USBH_ERRLOG("!! Write Process Fail !! \n");
          }
        }
        else {
          USBH_ERRLOG(" !! Could Not Create TEST.TXT File !! \n");
        }

        /* Safely release FileX allocation records and close handles */
        status = fx_media_close(&media);
        if (status != FX_SUCCESS) {
          USBH_ERRLOG("!! Close Media Fail !! \n");
        }

        is_media_opened = 0;
        msc_already_processed = 1;
      }
      else
      {
        USBH_ERRLOG("!! fx_media_open Fail, Error Code: 0x%X !!\n", status);
        msc_already_processed = 1; /* Safeguard against infinite mount retry loops on corrupted sectors */
      }
    }
  }
  else
  {
    /* CRITICAL FIX FOR HOT-SWAP: Device is disconnected, clear all states and system memory cache */
    msc_already_processed = 0;
    is_media_opened = 0;
    /* Force completely wiping the FX_MEDIA instance to forget old flash geometry/parameters */
    memset(&media, 0, sizeof(FX_MEDIA));
  }
  return status;
}

