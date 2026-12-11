/**********************************************************************
* $Id$        master.c            2012-05-04
*//**
* @file       master.c
* @brief      Main program for SBL master.
* @version    1.0
* @date       04. May. 2012
* @author     NXP MCU SW Application Team
* 
* Copyright(C) 2011, NXP Semiconductor
* All rights reserved.
*
***********************************************************************
* Software that is described herein is for illustrative purposes only
* which provides customers with programming information regarding the
* products. This software is supplied "AS IS" without any warranties.
* NXP Semiconductors assumes no responsibility or liability for the
* use of the software, conveys no license or title under any patent,
* copyright, or mask work right to the product. NXP Semiconductors
* reserves the right to make changes in the software without
* notification. NXP Semiconductors also make no representation or
* warranty that such application will be suitable for the specified
* use without further testing or modification.
* Permission to use, copy, modify, and distribute this software and its
* documentation is hereby granted, under NXP Semiconductors'
* relevant copyright in the software, without fee, provided that it
* is used in conjunction with NXP Semiconductors microcontrollers.  This
* copyright, permission, and disclaimer notice must appear in all copies of
* this code.
**********************************************************************/

#include "master.h"
#include "sbl_master.h"
#include "lpc_types.h"
#include "MFS_USB.h"
#include "Def.h"
#include "T4L.h"

extern pointer Rs485;
extern void WDogHandler(void);
extern device Device;
extern uint32_t ReadBlock(uint8_t *buffer,uint32_t size,uint32_t BlockNum);

/************************** PRIVATE VARIABLES *************************/

void StartSendingBlock(uint32_t BlockNum)
{
//   _PRINT(".");
}

/* With ARM and GHS toolsets, the entry point is main() - this will
   allow the linker to generate wrapper code to setup stacks, allocate
   heap area, and initialize and copy code and data segments. For GNU
   toolsets, the entry point is through __start() in the crt0_gnu.asm
   file, and that startup code will setup stacks and data */
int master_bootloader_main(void)
{
    SBL_RET_CODE     ret;
    SBL_CB_Type callbacks;
    //char ch[5];

	// Register Callback
    callbacks.UpgradeStartPFN = StartSendingBlock;
    callbacks.ReadFwDataPFN = ReadBlock;
    // SBL Init
    SBL_MasterInit();
    
    while(1)
    	{
    	WDogHandler();
        ret = SBL_MasterUpgradeFirmware(FALSE,&callbacks);
        if(ret == SBL_OK) break;
        else switch(ret)
            {
                case SBL_INVALID_PARAM:
                	return ret;
                case SBL_COMM_ERR:
                	return ret;
                case SBL_FLASH_WRITE_ERR:
                	return ret;
                case SBL_INVALID_CMD_ID:
                	return ret;
                case SBL_CHECKSUM_ERR:
                	return ret;
                case SBL_TIMEOUT_ERR:
                	return ret;
                default:
                	return ret;
            }
        }
    

    // Deinit SPI
    //SBL_DeInit();
   return 0;
}




