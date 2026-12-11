/*
 * Functions.c
 *
 *  Created on: Feb 17, 2014
 *      Author: CampaniM
 */

#include "Def.h"
#include "pid.h"
#include "gflib.h"
#define T4L_VARIABLES
#include "T4L.h"

extern device Device;
extern gvar gVar;
extern pointer Rs485;
extern rs485data Rs485Data[N_COM];

uint_16 ReadVoltage(uint_16 data);
void ClosedLoop(_mqx_uint motor);
void SetPID(_mqx_int motor);
void PI_Init(_mqx_int motor);
void PID_Reset_Integrator(_mqx_int motor);
void PID_Handler(_mqx_int motor);
void TemperaturePWMOut(void);

void T4Loader(void);
extern uint_32 File_Open;
extern void FileHandler(void);
extern int master_bootloader_main(void);
extern void ToDevice(char ModBusAdd, char Comm, _mqx_uint MemAdd, _mqx_uint NofReg);
extern _mqx_int IO_Exp_Loader(void);
extern uint32_t CheckFile(uint8_t *buffer);

#if 0
//Converte i dati dell'ADC in tensioni in Volt x 100
uint_16 ReadVoltage(uint_16 data)
{
_mqx_uint tempL;
uint_16 temp;

	tempL=((_mqx_uint)data)*ANEM_ANALOG_FSCALE;		//Calcolo tensione
	tempL /= ADC_FULLSCALE;
	temp = (uint_16)tempL;
	return temp;
}

uint ReadFlux(uint data,char unit)
{
signed long tempL;
uint temp;
	if(data<DELTAV) tempL=0;
	else tempL=(((signed long)(data-DELTAV))*VREF)/FULLSCALE;	//Calcolo tensione v.(2)
	if(Statics.Config&(unit?CONFIG_FLUX2_05V:CONFIG_FLUX1_05V))
		{
		if(tempL<0) tempL=0;
		tempL*=FLUXCOEFF_05V;
		}
	else
		{
		if(tempL>=FLUXZERO) tempL-=FLUXZERO;
		else tempL=0;
		tempL*=FLUXCOEFF;
		}
	tempL/=VMAX;
	tempL+=FLUXMIN;
	tempL-=(signed long)Statics.Unit[unit].QQ;
	tempL*=(signed long)Statics.Unit[unit].QM;
	tempL/=1000L;
	temp=(uint)tempL;
	return temp;
}
#endif

#if 0

void SetPID(_mqx_int motor)
{
PID_IO_type K_P,K_I,K_D;
	
	K_P = (PID_IO_type)Device.PID[motor].P;
	K_I = (PID_IO_type)Device.PID[motor].I;
	K_D = (PID_IO_type)Device.PID[motor].D;
	pid_Init(K_P,K_I,K_D,&gVar.pidData[motor]);
}

void ClosedLoop(_mqx_uint motor)
{
PID_IO_type inputValue,referenceValue,measurementValue;
_mqx_int sl;

	if(Device.Config[motor] & UPDATE_PID_MASK)
		{
		clrbit(Device.Config[motor],UPDATE_PID_MASK);
		SetPID(motor);
		}
	if(Device.Config[motor] & CLOSED_LOOP_MASK)
		{
		referenceValue = Device.Setpoint[motor]/10;
		measurementValue = Device.Flow[motor]/10;
		inputValue = pid_Controller(referenceValue, measurementValue, &gVar.pidData[motor]);
		if(inputValue < 0) inputValue = 0;
		sl = ((_mqx_int)inputValue*(_mqx_int)MAX_PWM_MOT);
		sl /= (_mqx_int)INT16_MAX;
		Device.PWM_Motor[motor] = ((uint_16)sl);
		//sl += (_mqx_int)MAX_PWM_MOT;
		//Device.PWM_Motor[motor] = (((uint_16)sl)/2);
		}
	else pid_Reset_Integrator(&gVar.pidData[motor]);

}

#endif

void ClosedLoop(_mqx_uint motor)
{
	if(gVar.BIOC36Selection)
		{
		if(Device.BIOC36.Config[motor] & UPDATE_PID_MASK)
			{
			clrbit(Device.BIOC36.Config[motor],UPDATE_PID_MASK);
			PI_Init(motor);
			}
		if(Device.BIOC36.Config[motor] & CLOSED_LOOP_MASK)	PID_Handler(motor);
		else PID_Reset_Integrator(motor);
		}
	else
		{
		if(Device.IOBASE.Config[motor] & UPDATE_PID_MASK)
			{
			clrbit(Device.IOBASE.Config[motor],UPDATE_PID_MASK);
			PI_Init(motor);
			}
		if(Device.IOBASE.Config[motor] & CLOSED_LOOP_MASK)	PID_Handler(motor);
		else PID_Reset_Integrator(motor);
		}

}

void PI_Init(_mqx_int motor)
{
	
	if(gVar.BIOC36Selection)
		{
		gVar.pi[motor].gfPICtrlParams.f32PropGain 		= FRAC32((float)Device.BIOC36.PID[motor].P/1000);
		gVar.pi[motor].gfPICtrlParams.f32IntegGain 		= FRAC32((float)Device.BIOC36.PID[motor].I/1000);
		gVar.pi[motor].gfPICtrlParams.w16PropGainShift 	= 4;
		gVar.pi[motor].gfPICtrlParams.w16IntegGainShift = 0;
		gVar.pi[motor].gfPICtrlParams.f32UpperLimit 	= FRAC32(1);
		gVar.pi[motor].gfPICtrlParams.f32LowerLimit 	= FRAC32(0.00);	
		gVar.pi[motor].gfRamp.f32RampDown = FRAC32(0.00);
		gVar.pi[motor].gfRamp.f32RampUp = FRAC32(0.00);
		}
	else
		{
		gVar.pi[motor].gfPICtrlParams.f32PropGain 		= FRAC32((float)Device.IOBASE.PID[motor].P/1000);
		gVar.pi[motor].gfPICtrlParams.f32IntegGain 		= FRAC32((float)Device.IOBASE.PID[motor].I/1000);
		gVar.pi[motor].gfPICtrlParams.w16PropGainShift 	= 4;
		gVar.pi[motor].gfPICtrlParams.w16IntegGainShift = 0;
		gVar.pi[motor].gfPICtrlParams.f32UpperLimit 	= FRAC32(1);
		gVar.pi[motor].gfPICtrlParams.f32LowerLimit 	= FRAC32(0.00);	
		gVar.pi[motor].gfRamp.f32RampDown = FRAC32(0.00);
		gVar.pi[motor].gfRamp.f32RampUp = FRAC32(0.00);
		}	
	
}

void PID_Reset_Integrator(_mqx_int motor)
{
	gVar.pi[motor].gfPICtrlParams.f32IntegPartK_1 	= FRAC32(0.0);
}

#define MAX_FLOW ADC_FULLSCALE/10
#define MAX_FLOW_DIG ADC_FULLSCALE
#define MAX_TEMP 6000

void PID_Handler(_mqx_int motor)
{
piCtrl*  p = &gVar.pi[motor];
//uint_16 temp;

	if(gVar.BIOC36Selection)
		{
		if(motor == TEMP_PID)
			{
			p->f32vActual = F32Div(Device.BIOC36.Temperature,MAX_TEMP);
			p->f32vRequired = F32Div(Device.BIOC36.Setpoint[motor],MAX_TEMP);
			
			p->f32vError	= F32Sub(F32Abs(p->f32vRequired),F32Abs(p->f32vActual));
			p->f32DutyCycle	= GFLIB_ControllerPIpAW(p->f32vError, &p->gfPICtrlParams);		
			
			gVar.TimerControlOnTemp = (Word16)F32Mul(Device.BIOC36.Temp_PID_TC, p->f32DutyCycle);
			gVar.TimerControlOnTemp *= 200;	//Timer a 5ms	(sec * 200)
			TemperaturePWMOut();
			}
		else
			{
			if(Device.BIOC36.Config[motor] & MAIN_ACH_FAN)
				{
				if(Device.BIOC36.Config[motor] & ANEM_DIG_MASK)
					{
					p->f32vActual = F32Div(Device.BIOC36.Flow[motor],MAX_FLOW_DIG);
					p->f32vRequired = F32Div(Device.BIOC36.Setpoint[motor],MAX_FLOW_DIG);
					}
				else
					{
					p->f32vActual = F32Div(Device.BIOC36.Flow[motor],MAX_FLOW);
					p->f32vRequired = F32Div(Device.BIOC36.Setpoint[motor],MAX_FLOW);
					}
				
				p->f32vError	= F32Sub(F32Abs(p->f32vRequired),F32Abs(p->f32vActual));
				p->f32DutyCycle	= GFLIB_ControllerPIpAW(p->f32vError, &p->gfPICtrlParams);		

				Device.BIOC36.PWM_Motor[motor]=(Word16)F32Mul(MAX_PWM_MOT, p->f32DutyCycle);
				}
			else
				{
				p->f32vActual = F32Div((Device.BIOC36.AnalogAN3/10),MAX_FLOW);			//Pressure RAW
				p->f32vRequired = F32Div((Device.BIOC36.Setpoint[motor]/10),MAX_FLOW);
				
				p->f32vError	= F32Sub(F32Abs(p->f32vRequired),F32Abs(p->f32vActual));
				//p->f32DutyCycle	= GFLIB_ControllerPIpAW(-(p->f32vError), &p->gfPICtrlParams);	
				
				if(motor == PRESS_PID)
					{
					p->f32DutyCycle	= GFLIB_ControllerPIpAW(-(p->f32vError), &p->gfPICtrlParams);				
					Device.BIOC36.PWM_Motor[motor]=(Word16)F32Mul(MAX_PWM_MOT, p->f32DutyCycle);
					//temp = (Word16)F32Mul(MAX_PWM_MOT, p->f32DutyCycle);
					//Device.BIOC36.PWM_Motor[motor]= MAX_PWM_MOT - temp;
					}
				else
					{
					p->f32DutyCycle	= GFLIB_ControllerPIpAW(p->f32vError, &p->gfPICtrlParams);		
					Device.BIOC36.PWM_Motor[motor]=(Word16)F32Mul(MAX_PWM_MOT, p->f32DutyCycle);
					}				
				}
			}	
		}
	else
		{		
		if(Device.IOBASE.Config[motor] & ANEM_DIG_MASK)
			{
			p->f32vActual = F32Div(Device.IOBASE.Flow[motor],MAX_FLOW_DIG);
			p->f32vRequired = F32Div(Device.IOBASE.Setpoint[motor],MAX_FLOW_DIG);
			}
		else
			{
			p->f32vActual = F32Div(Device.IOBASE.Flow[motor],MAX_FLOW);
			p->f32vRequired = F32Div(Device.IOBASE.Setpoint[motor],MAX_FLOW);
			}
		
		/* ramp */
		//p->f32vRamp = GFLIB_Ramp(p->f32vRequired, &p->gfRamp);
		
		/* controller */
		p->f32vError	= F32Sub(F32Abs(p->f32vRequired),F32Abs(p->f32vActual));
		p->f32DutyCycle	= GFLIB_ControllerPIpAW(p->f32vError, &p->gfPICtrlParams);		
		
		//Modifica per funzione vetro chiuso ISOTECH P
		if(Device.IOBASE.Config[motor] & CLOSED_LOOP_SPECIAL_MODE_MASK)
			{
			Device.IOBASE.PWM_Motor[motor]=(Word16)F32Mul(MAX_PWM_MOT, p->f32DutyCycle);
			//if((Device.IOBASE.PWM_Motor[motor]) > 7000) Device.IOBASE.PWM_Motor[motor] = 7000;
			if((Device.IOBASE.PWM_Motor[motor]) > Device.BIOC36.SetPWM_Motor[motor]) Device.IOBASE.PWM_Motor[motor] = Device.BIOC36.SetPWM_Motor[motor];
			}
		else 
			{
			Device.IOBASE.PWM_Motor[motor]=(Word16)F32Mul(MAX_PWM_MOT, p->f32DutyCycle);
			}
			
		//Fine modifica	
		
		//Device.IOBASE.PWM_Motor[motor]=(Word16)F32Mul(MAX_PWM_MOT, p->f32DutyCycle); //Commentato per modifica ISOTECH P
		}
	
}

void TemperaturePWMOut(void)
{
	if(( gVar.Timer5ms - gVar.TimerPIDTemp) < gVar.TimerControlOnTemp)
		{
		//DigOut_Heater_On;
		gVar.DigOutHeaterOn = 1;
		Device.BIOC36.HeaterStatus = 1;
		}
	else if(( gVar.Timer5ms - gVar.TimerPIDTemp) < (Device.BIOC36.Temp_PID_TC * 200))
		{
		//DigOut_Heater_Off;
		gVar.DigOutHeaterOn = 0;
		Device.BIOC36.HeaterStatus = 0;
		}
	else
		{
		gVar.TimerPIDTemp =  gVar.Timer5ms;
		}
}

void T4Loader(void)
{
	FileHandler();
	
	if(gVar.BIOC36Selection)
		{
		switch(T4L_Status)
			{
			case T4L_IDLE: break;
			case T4L_FILE_OPEN:
				if(Device.BIOC36.BootMode != T4_APP_MODE)
					{
					T4L_Status = T4L_BOOTMODE_INIT;
					break;
					}
				Device.BIOC36.BootMode = T4_ENTER_BOOT_MODE;
				T4L_Status = T4L_WAIT_BOOT_ACK;
			case T4L_WAIT_BOOT_ACK:
				if(Device.BIOC36.BootMode != T4_BOOT_MODE_ACK) break;
				T4L_Status = T4L_BOOTMODE_INIT;
			case T4L_BOOTMODE_INIT:
				if((gVar.Timer5ms - gVar.CommTimer) < COMM_TIMEOUT) break;
				T4L_Databuf = (char*)_mem_alloc_zero(T4L_DATABUF_SIZE);
				if(T4L_Databuf == NULL) goto T4BIOC36_ERROR;
				else if(CheckFile((uint8_t*)T4L_Databuf)) goto T4BIOC36_ERROR;
				T4L_Status = T4L_BOOTMODE;
			case T4L_BOOTMODE:
				if(master_bootloader_main()) goto T4BIOC36_ERROR;
				T4L_Status = T4L_BOOT_END;
				_mem_free(T4L_Databuf);
				Device.BIOC36.BootMode = 0;
			case T4L_BOOT_END:
				break;
			case T4L_IO_EXP_FILE_OPEN:
				if(Device.BIOC36.BootMode != T4_APP_MODE)
					{
					T4L_Status = T4L_IOEXP_INIT_BOOT;
					break;
					}
				Device.BIOC36.BootMode = T4_ENTER_IDLE_MODE;
				T4L_Status = T4L_WAIT_IDLE_ACK;
			case T4L_WAIT_IDLE_ACK:
				if(Device.BIOC36.BootMode != T4_BOOT_MODE_ACK) break;
				T4L_Status = T4L_IOEXP_INIT_BOOT;
			case T4L_IOEXP_INIT_BOOT:
				if((gVar.Timer5ms - gVar.CommTimer) < COMM_TIMEOUT) break;
				Rs485Data[MASTER_COM].Frame.Data[BUFWRITE] = 0;
				Rs485Data[MASTER_COM].Frame.Data[BUFWRITE+1] = T4_ENTER_BOOT_MODE;
				ToDevice(IO_EXP_MDODBUS_ADD,WRITECOMM,IOEXP_BOOT_ADD,1);
				write(Rs485, (char*)&Rs485Data[MASTER_COM].Frame, Rs485Data[MASTER_COM].NofTx);
				ioctl( Rs485, IO_IOCTL_SERIAL_WAIT_FOR_TC, NULL );
				T4L_Status = T4L_IOEXP_BOOTMODE;
			case T4L_IOEXP_BOOTMODE:
				T4L_Databuf = (char*)_mem_alloc_zero(T4L_DATABUF_SIZE);
				if(T4L_Databuf == NULL) goto T4BIOC36_ERROR;
				else if(CheckFile((uint8_t*)T4L_Databuf)) goto T4BIOC36_ERROR;
				_mem_free(T4L_Databuf);
				if(IO_Exp_Loader()) 
					{
					T4BIOC36_ERROR:
					_mem_free(T4L_Databuf);
					Device.BIOC36.BootMode = 0;
					T4L_Status = T4L_BOOT_ERR;
					break;
					}
				Rs485Data[MASTER_COM].Frame.Data[BUFWRITE] = T4_EXIT_IDLE_MODE;
				Rs485Data[MASTER_COM].Frame.Data[BUFWRITE+1] = 0;
				ToDevice(T4_MDODBUS_ADD,WRITECOMM,T4_TEST_COMMAND_ADD,1);
				write(Rs485, (char*)&Rs485Data[MASTER_COM].Frame, Rs485Data[MASTER_COM].NofTx);
				ioctl( Rs485, IO_IOCTL_SERIAL_WAIT_FOR_TC, NULL );
				Device.BIOC36.BootMode = 0;
				T4L_Status = T4L_BOOT_END;
				break;
			case T4L_BOOT_ERR:
				DBG_Led3_On;
				break;
			}
		}
	else
		{
		switch(T4L_Status)
			{
			case T4L_IDLE: break;
			case T4L_FILE_OPEN:
				if(Device.IOBASE.BootMode != T4_APP_MODE)
					{
					T4L_Status = T4L_BOOTMODE_INIT;
					break;
					}
				Device.IOBASE.BootMode = T4_ENTER_BOOT_MODE;
				T4L_Status = T4L_WAIT_BOOT_ACK;
			case T4L_WAIT_BOOT_ACK:
				if(Device.IOBASE.BootMode != T4_BOOT_MODE_ACK) break;
				T4L_Status = T4L_BOOTMODE_INIT;
			case T4L_BOOTMODE_INIT:
				if((gVar.Timer5ms - gVar.CommTimer) < COMM_TIMEOUT) break;
				T4L_Databuf = (char*)_mem_alloc_zero(T4L_DATABUF_SIZE);
				if(T4L_Databuf == NULL) goto T4_ERROR;
				else if(CheckFile((uint8_t*)T4L_Databuf)) goto T4_ERROR;
				T4L_Status = T4L_BOOTMODE;
			case T4L_BOOTMODE:
				if(master_bootloader_main()) goto T4_ERROR;
				T4L_Status = T4L_BOOT_END;
				_mem_free(T4L_Databuf);
				Device.IOBASE.BootMode = 0;
			case T4L_BOOT_END:
				break;
			case T4L_IO_EXP_FILE_OPEN:
				if(Device.IOBASE.BootMode != T4_APP_MODE)
					{
					T4L_Status = T4L_IOEXP_INIT_BOOT;
					break;
					}
				Device.IOBASE.BootMode = T4_ENTER_IDLE_MODE;
				T4L_Status = T4L_WAIT_IDLE_ACK;
			case T4L_WAIT_IDLE_ACK:
				if(Device.IOBASE.BootMode != T4_BOOT_MODE_ACK) break;
				T4L_Status = T4L_IOEXP_INIT_BOOT;
			case T4L_IOEXP_INIT_BOOT:
				if((gVar.Timer5ms - gVar.CommTimer) < COMM_TIMEOUT) break;
				Rs485Data[MASTER_COM].Frame.Data[BUFWRITE] = 0;
				Rs485Data[MASTER_COM].Frame.Data[BUFWRITE+1] = T4_ENTER_BOOT_MODE;
				ToDevice(IO_EXP_MDODBUS_ADD,WRITECOMM,IOEXP_BOOT_ADD,1);
				write(Rs485, (char*)&Rs485Data[MASTER_COM].Frame, Rs485Data[MASTER_COM].NofTx);
				ioctl( Rs485, IO_IOCTL_SERIAL_WAIT_FOR_TC, NULL );
				T4L_Status = T4L_IOEXP_BOOTMODE;
			case T4L_IOEXP_BOOTMODE:
				T4L_Databuf = (char*)_mem_alloc_zero(T4L_DATABUF_SIZE);
				if(T4L_Databuf == NULL) goto T4_ERROR;
				else if(CheckFile((uint8_t*)T4L_Databuf)) goto T4_ERROR;
				_mem_free(T4L_Databuf);
				if(IO_Exp_Loader()) 
					{
					T4_ERROR:
					_mem_free(T4L_Databuf);
					Device.IOBASE.BootMode = 0;
					T4L_Status = T4L_BOOT_ERR;
					break;
					}
				Rs485Data[MASTER_COM].Frame.Data[BUFWRITE] = T4_EXIT_IDLE_MODE;
				Rs485Data[MASTER_COM].Frame.Data[BUFWRITE+1] = 0;
				ToDevice(T4_MDODBUS_ADD,WRITECOMM,T4_TEST_COMMAND_ADD,1);
				write(Rs485, (char*)&Rs485Data[MASTER_COM].Frame, Rs485Data[MASTER_COM].NofTx);
				ioctl( Rs485, IO_IOCTL_SERIAL_WAIT_FOR_TC, NULL );
				Device.IOBASE.BootMode = 0;
				T4L_Status = T4L_BOOT_END;
				break;
			case T4L_BOOT_ERR:
				DBG_Led3_On;
				break;
			}			
		}

}
