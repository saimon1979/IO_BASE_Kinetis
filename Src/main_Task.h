#ifndef __usb_task_h__
#define __usb_task_h__
/**HEADER********************************************************************
* 
* Copyright (c) 2008 Freescale Semiconductor;
* All Rights Reserved
*
* Copyright (c) 1989-2008 ARC International;
* All Rights Reserved
*
*************************************************************************** 
*
* THIS SOFTWARE IS PROVIDED BY FREESCALE "AS IS" AND ANY EXPRESSED OR 
* IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES 
* OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED.  
* IN NO EVENT SHALL FREESCALE OR ITS CONTRIBUTORS BE LIABLE FOR ANY DIRECT, 
* INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES 
* (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR 
* SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) 
* HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, 
* STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING 
* IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF 
* THE POSSIBILITY OF SUCH DAMAGE.
*
**************************************************************************
*
* $FileName: USB_Task.h$
* $Version : 3.8.5.0$
* $Date    : Jun-6-2012$
*
* Comments:
*
*   This file contains the Test specific data structures and defines
*
*END************************************************************************/

#include "MFS_USB.h"

#include <string.h>
#include <lwmsgq.h>

#include "Def.h"

void main_task(uint_32);
extern _mqx_uint InitFTM0(void);
extern _mqx_uint OpenRs485(void);
extern _mqx_uint Rs485Handler(_mqx_uint com);
extern void ReadADC(void);
extern void ReadInputs(void);
extern char ReadDIP(void);
extern void SetOutputs(void);
extern _mqx_uint WDogHandler(void);
extern void T4Loader(void);
extern void IO_Exp_Loader(void);
extern void SHT_Handler(void);

task Task={0};
iostr IOVar;
device Device;
flow Flow[N_COM];
gvar gVar;
rs485data Rs485Data[N_COM];

pointer Rs485,Rs485_Atmel;
pointer Rs485_Passbox;			//PassBox
pointer Rs485_Remote;

#endif
