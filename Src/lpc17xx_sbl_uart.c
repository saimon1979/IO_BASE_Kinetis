/**********************************************************************
* $Id$		lpc17xx_sbl_spi.c			2012-05-04
*//**
* @file		lpc17xx_sbl_spi.c	
* @brief	Contain API for SBL transmission using SPI (Slave Role).
* @version	1.0
* @date		04. May. 2012
* @author	NXP MCU SW Application Team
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

#include "lpc_types.h"
#include "sbl.h"
#include "MFS_USB.h"
#include "Def.h"

extern pointer Rs485;

extern _mqx_uint WDogHandler(void);

/*********************************************************************//**
 * @brief      Read/Write data.
 * @param[in]  pBuffer  Store information about buffers for sending/receiving.
 * @return     SBL_OK/SBL_INVALID_PARAM/SBL_COMM_ERR
 **********************************************************************/
SBL_RET_CODE SBL_ReadWrite(PSBL_TRANSER_Type pBuffer)
{
    //SPI_DATA_SETUP_Type xferConfig;
	uint32_t i,n;
	WDogHandler();
	
    if((pBuffer->TxLen == 0 && pBuffer->RxLen == 0))
    {
        return SBL_OK;
    }

    if((pBuffer->TxBuf == NULL && pBuffer->TxLen > 0) ||
        (pBuffer->RxBuf == NULL && pBuffer->RxLen > 0))
        return SBL_INVALID_PARAM;

	//Dir485In;
    if(read(Rs485, pBuffer->RxBuf, pBuffer->RxLen)!=pBuffer->RxLen)
	return SBL_COMM_ERR;
	//Dir485Out;
    
    for(i=0;i<pBuffer->TxLen;)
    	{
    	WDogHandler();
    	if((pBuffer->TxLen - i) < BSPCFG_SCI0_QUEUE_SIZE) n = pBuffer->TxLen-i;
    	else n = BSPCFG_SCI0_QUEUE_SIZE;
    	i += write(Rs485, &pBuffer->TxBuf[i], n);
    	fflush( Rs485 );
    	ioctl( Rs485, IO_IOCTL_SERIAL_WAIT_FOR_TC, NULL );
    	}
    //if(i!=pBuffer->TxLen)	return SBL_ERR;

	//while(USART_TxEmpty==0) {};
	//Dir485In;

    return SBL_OK;
}



