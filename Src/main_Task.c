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
* $FileName: main_Task.c$
* $Version : 3.8.21.0$
* $Date    : Jun-6-2012$
*
* Comments:
*
*   This file is the main file for filesystem demo. Note that this example
*   is a multi tasking example and needs an operating system to run. This 
*   means that customers who are not using MQX should change the operating system
*   dependent code. An attempt has been made to comment out the code
*   however, a programmer must review all lines of code to ensure that
*   it correctly compiles with their libraries of operating system and
*   targetcompiler. This program has been compiled and tested for ARC AA3
*   processor with MQX real time operating system.
*
*END************************************************************************/


#include "main_task.h"

/*TASK*----------------------------------------------------------
*
* Task Name : main_task
* Comments  : 
*   This task installs a new ISR to replace the timer ISR.
*   It then waits for some time, finally printing out the
*   number of times the ISR ran.
*END*-----------------------------------------------------------*/

void main_task(uint_32 initial_data)
{
	if(ReadDIP()) gVar.BIOC36Selection = TRUE;
	else gVar.BIOC36Selection = FALSE;	
	
	//Versione 43 e 43+1 - Versione di produzione per IOBASE TECH e BIOC36
	//Versione 45 e 45+1 - Versione con modifica per ISOTECH P - ventilazione con valore massimo impostabile per funzionalità con pannello frontale chiuso
	//Versione 47 e 47+1 - Versione con registri per safemate - si può utilizzare anche per altre versioni in quanto i registri vengono scritti da app T4 safemate
	//Versione 49 e 49+1 - Versione con modifica numero blocchi flash per bootloader T4 - la modifica è necessaria per poter usare firmware T4 di dimensioni superiori ai 256K (ISOTECH ora supera questa soglia con introduzione del Dunk Tank) 
	//Versione 51 e 51+1 - Versione con modifica MAX FLOW PID per anemometri digitali
	//Versione 53 e 53+1 - Versione con modifica ANEM_DIG_MEANSIZE da 100 a 1000 per aumentare la media su anemometri digitali (per problema oscillazione)
	//Versione 55 e 55+1 - Versione con modifica coda registri su com remote per consentire lettura dall'esterno di tutti i 0x34 registri. Per SANOFI - Bioair
	//Versione 57 e 57+1 - Versione con controllo di sicurezza su movimentazioni vetro manuale per macchina Safemate Q
	//Versione 59 e 59+1 - Versione corretta con controllo di sicurezza su movimentazioni vetro manuale per macchina Safemate Q
	
	if(gVar.BIOC36Selection)
		{
		Device.BIOC36.SWVers = 59+1;		
		Device.BIOC36.BootMode = 0;
		}
	else
		{
		Device.IOBASE.SWVers = 59;				
		Device.IOBASE.BootMode = 0;
		}

	WDOG_InitPIN;
	
	if(InitFTM0())	_task_block();
	if(OpenRs485())	_task_block();
	
	for(;;)
		{
		Rs485Handler(SLAVE_COM);
		Rs485Handler(ATMEL_COM);		
		Rs485Handler(PASSBOX_COM);
		Rs485Handler(REMOTE_COM);

		ReadADC();
		if(WDogHandler())
			{
			ReadInputs();
			SetOutputs();
			}
		T4Loader();
		
		SHT_Handler();
		}

	fclose(Rs485);   
	fclose(Rs485_Atmel);   
	fclose(Rs485_Passbox);
	fclose(Rs485_Remote);

	_task_block();

}
