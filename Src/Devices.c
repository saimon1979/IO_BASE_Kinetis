/*
 * Devices.c
 *
 *  Created on: Feb 13, 2014
 *      Author: CampaniM
 */

#include "MFS_USB.h"
#include "Def.h"

void FTM0_isr(pointer);
_mqx_uint InitFTM0(void);
_mqx_uint OpenRs485(void);
_mqx_uint Rs485Handler(_mqx_uint com);
void UpdateFTMOInputs(_mqx_uint in);
void ReadADC(void);
void ReadInputs(void);
char ReadDIP(void);	//Passbox
void SetOutputs(void);
_mqx_uint WDogHandler(void);
void SashPosition(void);
void SHT_Handler(void);
void SHT_Read(void);

extern task Task;
extern iostr IOVar;
extern device Device;
extern flow Flow[];
extern pointer Rs485,Rs485_Atmel;
extern pointer Rs485_Passbox;
extern pointer Rs485_Remote;
extern rs485data Rs485Data[N_COM];
extern gvar gVar;

extern _mqx_uint Decode(_mqx_uint com);
extern void ExecuteComm(_mqx_uint com);
extern uint_16 ReadVoltage(uint_16 data);
extern void ClosedLoop(_mqx_uint motor);

uint_16 ReadVoltage(uint_16 data);

enum {RS485_IDLE=0,RS485_BUSY};

_mqx_uint InitFTM0(void)
{
#if 0
	gVar.ftmo_isr_ptr = _mem_alloc_zero((_mem_size)sizeof(FTM0_ISR_STRUCT));

	if(_int_install_isr(INT_FTM0,FTM0_isr,gVar.ftmo_isr_ptr) == NULL) return MQX_ERROR;

	EnableFTM0Int;
#endif

	FTM0_COMBINE |= (uint32_t)(
	                  FTM_COMBINE_DECAP3_MASK |
	                  FTM_COMBINE_DECAP2_MASK |
	                  FTM_COMBINE_DECAP1_MASK |
	                  FTM_COMBINE_DECAP0_MASK
	                 );

	return MQX_OK;
}

_mqx_uint OpenRs485(void)
{
	
	Rs485 = (pointer)fopen("ittya:", ( char const * )(IO_SERIAL_RAW_IO |
			IO_SERIAL_HW_485_FLOW_CONTROL | IO_SERIAL_NON_BLOCKING));
	
	if (Rs485 == NULL) return MQX_ERROR;
	
	Rs485_Passbox = (pointer)fopen("ittyb:", ( char const * )(IO_SERIAL_RAW_IO |
			IO_SERIAL_HW_485_FLOW_CONTROL | IO_SERIAL_NON_BLOCKING));
	
	if (Rs485_Passbox == NULL) return MQX_ERROR;

	Rs485_Remote = (pointer)fopen("ittyd:", ( char const * )(IO_SERIAL_RAW_IO |
			IO_SERIAL_HW_485_FLOW_CONTROL | IO_SERIAL_NON_BLOCKING));
	
	if (Rs485_Remote == NULL) return MQX_ERROR;
  
	Rs485_Atmel = (pointer)fopen("ittyc:", ( char const * )(IO_SERIAL_RAW_IO |
			IO_SERIAL_NON_BLOCKING));
	
	if (Rs485_Atmel == NULL) return MQX_ERROR;
	
	fflush(Rs485);
	fflush(Rs485_Passbox);
	fflush(Rs485_Atmel);
	fflush(Rs485_Remote);

	Rs485Data[SLAVE_COM].ModBusAdd = IO_BASE_MDODBUS_ADD;	//IO_BASE_MDODBUS_ADD;	Passbox
	Rs485Data[SLAVE_COM].Status = RS485_IDLE;
	Rs485Data[SLAVE_COM].P_Buf485 = (char*)&Rs485Data[SLAVE_COM].Frame;

	Rs485Data[ATMEL_COM].ModBusAdd = IO_BASE_MDODBUS_ADD;
	Rs485Data[ATMEL_COM].Status = RS485_IDLE;
	Rs485Data[ATMEL_COM].P_Buf485 = (char*)&Rs485Data[ATMEL_COM].Frame;

	Rs485Data[PASSBOX_COM].ModBusAdd = IO_BASE_PASSBOX_MDODBUS_ADD;
	Rs485Data[PASSBOX_COM].Status = RS485_IDLE;
	Rs485Data[PASSBOX_COM].P_Buf485 = (char*)&Rs485Data[PASSBOX_COM].Frame;

	Rs485Data[REMOTE_COM].ModBusAdd = IO_BASE_MDODBUS_ADD;
	Rs485Data[REMOTE_COM].Status = RS485_IDLE;
	Rs485Data[REMOTE_COM].P_Buf485 = (char*)&Rs485Data[REMOTE_COM].Frame;	
	
	return MQX_OK;
}

/*ISR*-----------------------------------------------------------
*
* ISR Name : FTM0_isr
*END*-----------------------------------------------------------*/

void FTM0_isr(pointer user_isr_ptr)
{
	FTM0_ISR_STRUCT_PTR  isr_ptr = user_isr_ptr;
	int_16 temp;
	
	if(gVar.BIOC36Selection)
		{
		if(FTM0_C0SC & FTM_CnSC_CHF_MASK)
			{
			if((temp = ((int_16)FTM0_CNT - isr_ptr->FTM0_Counter[TACHO1])))
				{
				if((gVar.Timer5ms - isr_ptr->Timer5ms[TACHO1])>MAX_FTM0_TIME) Device.BIOC36.Tacho[MOTOR1] = 0;
				else if(temp>0) Device.BIOC36.Tacho[MOTOR1] = (uint_16)(FTM0_FREQUENCY_X10/temp);
				}
			clrbit(FTM0_C0SC,FTM_CnSC_CHF_MASK);
			isr_ptr->FTM0_Counter[TACHO1] = FTM0_CNT;
			isr_ptr->Timer5ms[TACHO1] = gVar.Timer5ms;
			}
		if(FTM0_C2SC & FTM_CnSC_CHF_MASK)
			{
			if((temp = ((int_16)FTM0_CNT - isr_ptr->FTM0_Counter[TACHO2])))
				{
				if((gVar.Timer5ms - isr_ptr->Timer5ms[TACHO2])>MAX_FTM0_TIME) Device.BIOC36.Tacho[MOTOR2] = 0;
				else if(temp>0) Device.BIOC36.Tacho[MOTOR2] = (uint_16)(FTM0_FREQUENCY_X10/temp);
				}
			clrbit(FTM0_C2SC,FTM_CnSC_CHF_MASK);
			isr_ptr->FTM0_Counter[TACHO2] = FTM0_CNT;
			isr_ptr->Timer5ms[TACHO2] = gVar.Timer5ms;
			}
		if(FTM0_C6SC & FTM_CnSC_CHF_MASK)
			{
			if((temp=((int_16)FTM0_CNT - isr_ptr->FTM0_Counter[ANEMDIG1])))
				{
				if((gVar.Timer5ms - isr_ptr->Timer5ms[ANEMDIG1])>MAX_FTM0_TIME) Device.BIOC36.AnemDig[MOTOR1] = 0;
				else if(temp>0) Device.BIOC36.AnemDig[MOTOR1] = (uint_16)(FTM0_FREQUENCY_X10/temp);
				}
			clrbit(FTM0_C6SC,FTM_CnSC_CHF_MASK);
			isr_ptr->FTM0_Counter[ANEMDIG1] = FTM0_CNT;
			isr_ptr->Timer5ms[ANEMDIG1] = gVar.Timer5ms;
			}
		if(FTM0_C4SC & FTM_CnSC_CHF_MASK)
			{
			if((temp=((int_16)FTM0_CNT - isr_ptr->FTM0_Counter[ANEMDIG2])))
				{
				if((gVar.Timer5ms - isr_ptr->Timer5ms[ANEMDIG2])>MAX_FTM0_TIME) Device.BIOC36.AnemDig[MOTOR2] = 0;
				else if(temp>0) Device.BIOC36.AnemDig[MOTOR2] = (uint_16)(FTM0_FREQUENCY_X10/temp);
				}
			clrbit(FTM0_C4SC,FTM_CnSC_CHF_MASK);
			isr_ptr->FTM0_Counter[ANEMDIG2] = FTM0_CNT;
			isr_ptr->Timer5ms[ANEMDIG2] = gVar.Timer5ms;
			}
		}
	else
		{
		if(FTM0_C0SC & FTM_CnSC_CHF_MASK)
			{
			if((temp = ((int_16)FTM0_CNT - isr_ptr->FTM0_Counter[TACHO1])))
				{
				if((gVar.Timer5ms - isr_ptr->Timer5ms[TACHO1])>MAX_FTM0_TIME) Device.IOBASE.Tacho[MOTOR1] = 0;		//corretta la variabile Device.IOBASE.Tacho - se servirà occorre ricompilare
				else if(temp>0) Device.IOBASE.Tacho[MOTOR1] = (uint_16)(FTM0_FREQUENCY_X10/temp);
				}
			clrbit(FTM0_C0SC,FTM_CnSC_CHF_MASK);
			isr_ptr->FTM0_Counter[TACHO1] = FTM0_CNT;
			isr_ptr->Timer5ms[TACHO1] = gVar.Timer5ms;
			}
		if(FTM0_C2SC & FTM_CnSC_CHF_MASK)
			{
			if((temp = ((int_16)FTM0_CNT - isr_ptr->FTM0_Counter[TACHO2])))
				{
				if((gVar.Timer5ms - isr_ptr->Timer5ms[TACHO2])>MAX_FTM0_TIME) Device.IOBASE.Tacho[MOTOR2] = 0;
				else if(temp>0) Device.IOBASE.Tacho[MOTOR2] = (uint_16)(FTM0_FREQUENCY_X10/temp);
				}
			clrbit(FTM0_C2SC,FTM_CnSC_CHF_MASK);
			isr_ptr->FTM0_Counter[TACHO2] = FTM0_CNT;
			isr_ptr->Timer5ms[TACHO2] = gVar.Timer5ms;
			}
		if(FTM0_C6SC & FTM_CnSC_CHF_MASK)
			{
			if((temp=((int_16)FTM0_CNT - isr_ptr->FTM0_Counter[ANEMDIG1])))
				{
				if((gVar.Timer5ms - isr_ptr->Timer5ms[ANEMDIG1])>MAX_FTM0_TIME) Device.IOBASE.AnemDig[MOTOR1] = 0;
				else if(temp>0) Device.IOBASE.AnemDig[MOTOR1] = (uint_16)(FTM0_FREQUENCY_X10/temp);
				}
			clrbit(FTM0_C6SC,FTM_CnSC_CHF_MASK);
			isr_ptr->FTM0_Counter[ANEMDIG1] = FTM0_CNT;
			isr_ptr->Timer5ms[ANEMDIG1] = gVar.Timer5ms;
			}
		if(FTM0_C4SC & FTM_CnSC_CHF_MASK)
			{
			if((temp=((int_16)FTM0_CNT - isr_ptr->FTM0_Counter[ANEMDIG2])))
				{
				if((gVar.Timer5ms - isr_ptr->Timer5ms[ANEMDIG2])>MAX_FTM0_TIME) Device.IOBASE.AnemDig[MOTOR2] = 0;
				else if(temp>0) Device.IOBASE.AnemDig[MOTOR2] = (uint_16)(FTM0_FREQUENCY_X10/temp);
				}
			clrbit(FTM0_C4SC,FTM_CnSC_CHF_MASK);
			isr_ptr->FTM0_Counter[ANEMDIG2] = FTM0_CNT;
			isr_ptr->Timer5ms[ANEMDIG2] = gVar.Timer5ms;
			}		
		}
		   

	//isr_ptr = (FTM0_ISR_STRUCT_PTR)user_isr_pDevice.IOBASE
}

_mqx_uint Rs485Handler(_mqx_uint com)
{
_mqx_uint bytes=0,i;
_mqx_uint timer1,timer0;
pointer pRs485;

	switch(com)
	{
	case SLAVE_COM: pRs485 = Rs485; break;
	case ATMEL_COM: pRs485 = Rs485_Atmel; break;
	case PASSBOX_COM: pRs485 = Rs485_Passbox; break;			//Passbox
	case REMOTE_COM: pRs485 = Rs485_Remote; break;
	}

switch(Rs485Data[com].Status)
	{
	case RS485_IDLE: case RS485_BUSY:
		bytes = read( pRs485, Rs485Data[com].Buf485, 1 );
		if(bytes)
			{
			Rs485Data[com].Status = RS485_BUSY;
			for(i=0;i<bytes;i++)
				{
				*Rs485Data[com].P_Buf485 = Rs485Data[com].Buf485[i];
				if((Rs485Data[com].P_Buf485-(char*)&Rs485Data[com].Frame)<FRAMEEND)
					Rs485Data[com].P_Buf485++;
				}
			_time_get_ticks(&Rs485Data[com].Rs485_timer[0]);
			}
		else if(Rs485Data[com].Status == RS485_IDLE) goto EXIT;
		_time_get_ticks(&Rs485Data[com].Rs485_timer[1]);
		timer1 = Rs485Data[com].Rs485_timer[1].HW_TICKS;
		timer0 = Rs485Data[com].Rs485_timer[0].HW_TICKS;
		if(timer1 < timer0) timer1 += HWTICKS_1TICK;
		if((timer1 - timer0) < MYTIKS_1msDELAY) goto EXIT;
		Rs485Data[com].FrameEnd = Rs485Data[com].P_Buf485-1;
		Rs485Data[com].P_Buf485 = (char*)&Rs485Data[com].Frame;
		if(Decode(com))
			{
			if(com == SLAVE_COM) gVar.CommTimer = gVar.Timer5ms;
			ExecuteComm(com);
			if(((DigIn_DIP1 == 0) && (DigIn_DIP2 == 0)) || ((DigIn_DIP1) && (DigIn_DIP2)))		
				write( pRs485, (char*)&Rs485Data[com].Frame, Rs485Data[com].NofTx);
			_time_delay(5);
			fflush( pRs485 );
			ioctl( pRs485, IO_IOCTL_SERIAL_WAIT_FOR_TC, NULL );
			}
		Rs485Data[com].Status = RS485_IDLE;
		break;
	}
	EXIT:
	if(com < N_COM - 1)
	{
		if(gVar.BIOC36Selection) Device.BIOC36.Error0[com] = Device.BIOC36.Error[com];
		else Device.IOBASE.Error0[com] = Device.IOBASE.Error[com];
	}
	return Rs485Data[com].Status;
}

void UpdateFTMOInputs(_mqx_uint in)
{
_mqx_uint cnt_edge1,cnt_edge2,counts;
static _mqx_uint old_edge[FTM0_DIGIN];
static _mqx_uint old_edge_cnt[FTM0_DIGIN];
uint_16 value;

	switch(in)
		{
		case TACHO1:
			cnt_edge1 = FTM0_C0V;
			cnt_edge2 = FTM0_C1V;
			break;
		case TACHO2:
			cnt_edge1 = FTM0_C2V;
			cnt_edge2 = FTM0_C3V;
			break;
		case ANEMDIG1:
			cnt_edge1 = FTM0_C6V;
			cnt_edge2 = FTM0_C7V;
			break;
		case ANEMDIG2:
			cnt_edge1 = FTM0_C4V;
			cnt_edge2 = FTM0_C5V;
			break;
		}

	if(old_edge[in] != cnt_edge1)
		{
		if(old_edge_cnt[in] == MAX_FTM0_TIME) value = 0;
		else
			{
			if(cnt_edge2 <= cnt_edge1) cnt_edge2 += 0x10000;
			counts = cnt_edge2 - cnt_edge1;
			value = (uint_16)(FTM0_FREQUENCY_X10/counts);
			}
		old_edge[in] = cnt_edge1;
		old_edge_cnt[in] = 0;
		}
	else if(old_edge_cnt[in] < MAX_FTM0_TIME)
		{
		old_edge_cnt[in]++;
		return;
		}
	else value = 0;
	
	if(gVar.BIOC36Selection)
		{
		switch(in)
			{
			case TACHO1:
				Device.BIOC36.Tacho[MOTOR1] = value;
				break;
			case TACHO2:
				Device.BIOC36.Tacho[MOTOR2] = value;
				break;
			case ANEMDIG1:
				Device.BIOC36.AnemDig[MOTOR1] = IOVar.DigSum[MOTOR1]/ANEM_DIG_MEANSIZE;
				IOVar.DigSum[MOTOR1] += value;
				IOVar.DigSum[MOTOR1] -= Device.BIOC36.AnemDig[MOTOR1];
				break;
			case ANEMDIG2:
				Device.BIOC36.AnemDig[MOTOR2] = IOVar.DigSum[MOTOR2]/ANEM_DIG_MEANSIZE;
				IOVar.DigSum[MOTOR2] += value;
				IOVar.DigSum[MOTOR2] -= Device.BIOC36.AnemDig[MOTOR2];
				break;
			}
		}
	else
		{
		switch(in)
			{
			case TACHO1:
				Device.IOBASE.Tacho[MOTOR1] = value;
				break;
			case TACHO2:
				Device.IOBASE.Tacho[MOTOR2] = value;
				break;
			case ANEMDIG1:
				Device.IOBASE.AnemDig[MOTOR1] = IOVar.DigSum[MOTOR1]/ANEM_DIG_MEANSIZE;		//Saimon - modifica filtro temporale - portare a 1000
				IOVar.DigSum[MOTOR1] += value;
				IOVar.DigSum[MOTOR1] -= Device.IOBASE.AnemDig[MOTOR1];
				break;
			case ANEMDIG2:
				Device.IOBASE.AnemDig[MOTOR2] = IOVar.DigSum[MOTOR2]/ANEM_DIG_MEANSIZE;		//Saimon - modifica filtro temporale - portare a 1000
				IOVar.DigSum[MOTOR2] += value;
				IOVar.DigSum[MOTOR2] -= Device.IOBASE.AnemDig[MOTOR2];
				break;
			}
		}
}

void ReadADC(void)
{
	if(gVar.BIOC36Selection)
		{
		switch(ADC_ANEMChannel)
			{
			case ADCSTOPPED:
				StartADC_ANEM1;
				break;
			case ADCCH_ANEM1:
				if(ADC_ANEMComplete==0) break;
				Device.BIOC36.AnemAnalog[MOTOR1] = IOVar.ADCSum[MOTOR1]/ADC_MEANSIZE;
				IOVar.ADCSum[MOTOR1] += ADC0_RA;
				IOVar.ADCSum[MOTOR1] -= Device.BIOC36.AnemAnalog[MOTOR1];
				StartADC_ANEM2;
				break;
			case ADCCH_ANEM2:
				if(ADC_ANEMComplete==0) break;
				Device.BIOC36.AnemAnalog[MOTOR2] = IOVar.ADCSum[MOTOR2]/ADC_MEANSIZE;
				IOVar.ADCSum[MOTOR2] += ADC0_RA;
				IOVar.ADCSum[MOTOR2] -= Device.BIOC36.AnemAnalog[MOTOR2];
				StartADC_AN3;
			case ADCCH_AN3:
				if(ADC_ANEMComplete==0) break;
				Device.BIOC36.AnalogAN3 = IOVar.ADCSumAN3/ADC_MEANSIZE;
				IOVar.ADCSumAN3 += ADC0_RA;
				IOVar.ADCSumAN3 -= Device.BIOC36.AnalogAN3;
				StartADC_ANEM1;
				break;
				break;
			}
	
		switch(ADC_SASHChannel)
			{
			case ADCSTOPPED:
				StartADC_SASH;
				break;
			case ADCCH_SASH:
				if(ADC_SASHComplete==0) break;
				Device.BIOC36.SashPosition = IOVar.ADCSumSASH/ADC_MEANSIZE;
				IOVar.ADCSumSASH += ADC1_RA;
				IOVar.ADCSumSASH -= Device.BIOC36.SashPosition;
				//StartADC_ANEM2;
				break;
			}	
	
		if((DigIn_DIP1) && (DigIn_DIP2))			
			{
			Device.BIOC36.AnemAnalog[MOTOR1] /= 2;
			Device.BIOC36.AnemAnalog[MOTOR2] /= 2;
			}
		}
	else
		{
		switch(ADC_ANEMChannel)
			{
			case ADCSTOPPED:
				StartADC_ANEM1;
				break;
			case ADCCH_ANEM1:
				if(ADC_ANEMComplete==0) break;
				Device.IOBASE.AnemAnalog[MOTOR1] = IOVar.ADCSum[MOTOR1]/ADC_MEANSIZE;
				IOVar.ADCSum[MOTOR1] += ADC0_RA;
				IOVar.ADCSum[MOTOR1] -= Device.IOBASE.AnemAnalog[MOTOR1];
				StartADC_ANEM2;
				break;
			case ADCCH_ANEM2:
				if(ADC_ANEMComplete==0) break;
				Device.IOBASE.AnemAnalog[MOTOR2] = IOVar.ADCSum[MOTOR2]/ADC_MEANSIZE;
				IOVar.ADCSum[MOTOR2] += ADC0_RA;
				IOVar.ADCSum[MOTOR2] -= Device.IOBASE.AnemAnalog[MOTOR2];
				StartADC_AN3;
			case ADCCH_AN3:
				if(ADC_ANEMComplete==0) break;
				Device.IOBASE.AnalogAN3 = IOVar.ADCSumAN3/ADC_MEANSIZE;
				IOVar.ADCSumAN3 += ADC0_RA;
				IOVar.ADCSumAN3 -= Device.IOBASE.AnalogAN3;
				StartADC_ANEM1;
				break;
				break;
			}
	
		switch(ADC_SASHChannel)
			{
			case ADCSTOPPED:
				StartADC_SASH;
				break;
			case ADCCH_SASH:
				if(ADC_SASHComplete==0) break;
				Device.IOBASE.SashPosition = IOVar.ADCSumSASH/ADC_MEANSIZE;
				IOVar.ADCSumSASH += ADC1_RA;
				IOVar.ADCSumSASH -= Device.IOBASE.SashPosition;
				//StartADC_ANEM2;
				break;
			}	
	
		if((DigIn_DIP1) && (DigIn_DIP2))			
			{
			Device.IOBASE.AnemAnalog[MOTOR1] /= 2;
			Device.IOBASE.AnemAnalog[MOTOR2] /= 2;
			}
		}		

}

void ReadInputs(void)
{
_mqx_uint in;

	in = ((~GPIOB_PDIR) & INB_INLOW_NPN_MASK);
	in |= (GPIOB_PDIR & INB_INLOW_PNP_MASK);
	in |= ((GPIOB_PDIR & INB_INHI_MASK)>>INB_INHI_RSHIFT);
	in |= ((GPIOB_PDIR & INB_DIP_DOOR_MASK)>>INB_DIP_DOOR_RSHIFT);
	//in |= ((GPIOC_PDIR & INC_RAW_MASK)>>INC_RAW_RSHIFT);				//Non esistono più - ROW tastiera a membrana
	if(IOVar.TempInput!=in)
		{
		IOVar.TempInput=in;
		IOVar.SampOk=0;
		}
	else if(IOVar.SampOk<DIG_SAMPLE_FILTER) IOVar.SampOk++;
	else
		{
		if(gVar.BIOC36Selection) Device.BIOC36.Input=((~in)&IN_MASK);
		else Device.IOBASE.Input=((~in)&IN_MASK);
		}
	
	UpdateFTMOInputs(TACHO1);
	UpdateFTMOInputs(TACHO2);
	UpdateFTMOInputs(ANEMDIG1);
	UpdateFTMOInputs(ANEMDIG2);

	if(gVar.BIOC36Selection)
		{
		if((DigIn_DIP1) && (DigIn_DIP2))
			{
			Device.BIOC36.AnemDig[MOTOR1] /= 2;
			Device.BIOC36.AnemDig[MOTOR2] /= 2;
			}
		
		if(Device.BIOC36.Config[MOTOR1] & ANEM_DIG_MASK) Device.BIOC36.Flow[MOTOR1] = Device.BIOC36.AnemDig[MOTOR1];
		else Device.BIOC36.Flow[MOTOR1] = Device.BIOC36.AnemAnalog[MOTOR1]/10;
		if(Device.BIOC36.Config[MOTOR2] & ANEM_DIG_MASK) Device.BIOC36.Flow[MOTOR2] = Device.BIOC36.AnemDig[MOTOR2];
		else Device.BIOC36.Flow[MOTOR2] = Device.BIOC36.AnemAnalog[MOTOR2]/10;
		}
	else
		{
		if((DigIn_DIP1) && (DigIn_DIP2))
			{
			Device.IOBASE.AnemDig[MOTOR1] /= 2;
			Device.IOBASE.AnemDig[MOTOR2] /= 2;
			}
		
		if(Device.IOBASE.Config[MOTOR1] & ANEM_DIG_MASK) Device.IOBASE.Flow[MOTOR1] = Device.IOBASE.AnemDig[MOTOR1];
		else Device.IOBASE.Flow[MOTOR1] = Device.IOBASE.AnemAnalog[MOTOR1]/10;
		if(Device.IOBASE.Config[MOTOR2] & ANEM_DIG_MASK) Device.IOBASE.Flow[MOTOR2] = Device.IOBASE.AnemDig[MOTOR2];
		else Device.IOBASE.Flow[MOTOR2] = Device.IOBASE.AnemAnalog[MOTOR2]/10;
		}

}

char ReadDIP(void)
{
_mqx_uint in;

	in = ~((GPIOB_PDIR & INB_DIP_MASK)>>INB_DIP_RSHIFT);
	if(in & BIOC36_SELECTION)
		return 1;
	else 
		return 0;
}

void SetOutputs(void)
{
_mqx_uint out;
	
	if(gVar.BIOC36Selection)
		{
		out = GPIOB_PDOR;
		out &= WDOG_DBG_LED_PINS; 
		out |= ((((_mqx_uint)Device.BIOC36.Output2) & OUT2B_OUT_RL8_RL9_MASK)<<OUT2B_OUT_RL8_RL9_LSHIFT);
		out |= ((((_mqx_uint)Device.BIOC36.Output2) & OUT2B_RL1_MASK)<<OUT2B_RL1_LSHIFT);
		GPIOB_PDOR = (out & OUTB_MASK);
		out = GPIOC_PDIR & (~OUTC_MASK);
		out |= ((((_mqx_uint)Device.BIOC36.Output1) & OUT1C_EN_RAS_PWR)<<OUT1C_EN_RAS_PWR_LSHIFT);
		out |= ((((_mqx_uint)Device.BIOC36.Output1) & OUT1C_RL567_MASK)<<OUT1C_RL567_LSHIFT);
		GPIOC_PDOR = (out);// & OUTC_MASK);
		out = ((((_mqx_uint)Device.BIOC36.Output2) & OUT2D_RL34_MASK)<<OUT2D_RL34_LSHIFT);
		if(Device.BIOC36.Config[TEMP_PID] & CLOSED_LOOP_MASK)
		{
			out |= ((((_mqx_uint)Device.BIOC36.Output2) & OUT2D_RL0_MASK)<<OUT2D_RL02_LSHIFT);	
			if(gVar.DigOutHeaterOn) out |= OUT_HEATER_PIN;
		}
		else
		{
			out |= ((((_mqx_uint)Device.BIOC36.Output2) & OUT2D_RL02_MASK)<<OUT2D_RL02_LSHIFT);
		}
		GPIOD_PDOR = (out & OUTD_MASK);
		out = ((((_mqx_uint)Device.BIOC36.Output2) & OUT2E_BUZZ_MASK)<<OUT2E_BUZZ_LSHIFT);
		out |= ((((_mqx_uint)Device.BIOC36.Output2) & OUT2E_OUT012_MASK)>>OUT2E_OUT012_RSHIFT);
		out |= ((((_mqx_uint)Device.BIOC36.Output2) & OUT2E_OUT3_RAS_MASK)<<OUT2E_OUT3_RAS_LSHIFT);
		GPIOE_PDOR = (out & OUTE_MASK);
	
		
		if(Device.BIOC36.Out0_10V > MAX_DAC_OUT) Device.BIOC36.Out0_10V = MAX_DAC_OUT;
		out = Device.BIOC36.Out0_10V*DAC_FULLSCALE;
		out /= MAX_DAC_OUT;
		DAC0_DAT0L = lobyte(out);
		DAC0_DAT0H = hibyte(out);
	
		if((gVar.Timer5ms % SPEED_CONTROL_TIME) == 0)
			{
			ClosedLoop(MOTOR1);
			ClosedLoop(MOTOR2);
			ClosedLoop(TEMP_PID);
			}
		
		if((Device.BIOC36.Config[MOTOR1] & CLOSED_LOOP_MASK)==0)
			Device.BIOC36.PWM_Motor[MOTOR1] = Device.BIOC36.SetPWM_Motor[MOTOR1];
	
		if(Device.BIOC36.PWM_Motor[MOTOR1] > MAX_PWM_MOT) Device.BIOC36.PWM_Motor[MOTOR1] = MAX_PWM_MOT;
		out = Device.BIOC36.PWM_Motor[MOTOR1] * FTM1_MOD;
		out /= MAX_PWM_MOT;
		FTM1_C0V = out;
	
		if((Device.BIOC36.Config[MOTOR2] & CLOSED_LOOP_MASK)==0)
			Device.BIOC36.PWM_Motor[MOTOR2] = Device.BIOC36.SetPWM_Motor[MOTOR2];
		
		if(Device.BIOC36.PWM_Motor[MOTOR2] > MAX_PWM_MOT) Device.BIOC36.PWM_Motor[MOTOR2] = MAX_PWM_MOT;
		out = Device.BIOC36.PWM_Motor[MOTOR2]* FTM1_MOD;
		out /= MAX_PWM_MOT;
		FTM1_C1V = out;
	
		if((Device.BIOC36.Config[TEMP_PID] & CLOSED_LOOP_MASK)==0)
			{
			//DigOut_Heater_Off;
			gVar.DigOutHeaterOn = 0;
			Device.BIOC36.HeaterStatus = 0;
			gVar.TimerPIDTemp = gVar.Timer5ms;
			}	
		}
	else
		{
		SashPosition();
		
		out = GPIOB_PDOR;
		out &= WDOG_DBG_LED_PINS; 
		out |= ((((_mqx_uint)Device.IOBASE.Output2) & OUT2B_OUT_RL8_RL9_MASK)<<OUT2B_OUT_RL8_RL9_LSHIFT);
		out |= ((((_mqx_uint)Device.IOBASE.Output2) & OUT2B_RL1_MASK)<<OUT2B_RL1_LSHIFT);
		GPIOB_PDOR = (out & OUTB_MASK);
		out = GPIOC_PDIR & (~OUTC_MASK);
		out |= ((((_mqx_uint)Device.IOBASE.Output1) & OUT1C_EN_RAS_PWR)<<OUT1C_EN_RAS_PWR_LSHIFT);
		out |= ((((_mqx_uint)Device.IOBASE.Output1) & OUT1C_RL567_MASK)<<OUT1C_RL567_LSHIFT);
		GPIOC_PDOR = (out);// & OUTC_MASK);
		
		gVar.Output2 = Device.IOBASE.Output2;
		if(DigOut_SAFEMATEQ_SASH_UPISON) 
			{
			gVar.NewSashStatus = DigOut_SAFEMATEQ_SASH_UPISON;
			if(DigOut_SAFEMATEQ_SASH_DOWNISON) 
				{
				gVar.NewSashStatus = 0;
				DigOut_SAFEMATEQ_SASH_UP_OFF;
				DigOut_SAFEMATEQ_SASH_DOWN_OFF;
				}
			}
		else if(DigOut_SAFEMATEQ_SASH_DOWNISON) gVar.NewSashStatus = DigOut_SAFEMATEQ_SASH_DOWNISON;
		else gVar.NewSashStatus = 0;
		if(gVar.OldSashStatus != gVar.NewSashStatus)
			{
			if((gVar.NewSashStatus == 0) || ((gVar.OldSashStatus != 0) && (gVar.NewSashStatus != 0)))
				{
				gVar.TimerSashControl = gVar.Timer5ms;
				//gVar.PrevSashMovement = gVar.OldSashStatus;
				}
			}
		if(DigOut_SAFEMATEQ_SASH_UPISON)
			{
			if((gVar.Timer5ms - gVar.TimerSashControl) < 60)// && (gVar.PrevSashMovement != DigOut_SAFEMATEQ_SASH_UPISON)) 
				{
				DigOut_SAFEMATEQ_SASH_UP_OFF;
				}
			}
		else if(DigOut_SAFEMATEQ_SASH_DOWNISON)
			{
			if((gVar.Timer5ms - gVar.TimerSashControl) < 60)// && (gVar.PrevSashMovement != DigOut_SAFEMATEQ_SASH_DOWNISON)) 
				{
				DigOut_SAFEMATEQ_SASH_DOWN_OFF;
				}
			}
		gVar.OldSashStatus = gVar.NewSashStatus;			
		
		out = ((((_mqx_uint)gVar.Output2) & OUT2D_RL34_MASK)<<OUT2D_RL34_LSHIFT);
		out |= ((((_mqx_uint)gVar.Output2) & OUT2D_RL02_MASK)<<OUT2D_RL02_LSHIFT);
		GPIOD_PDOR = (out & OUTD_MASK);
		out = ((((_mqx_uint)Device.IOBASE.Output2) & OUT2E_BUZZ_MASK)<<OUT2E_BUZZ_LSHIFT);
		out |= ((((_mqx_uint)Device.IOBASE.Output2) & OUT2E_OUT012_MASK)>>OUT2E_OUT012_RSHIFT);
		out |= ((((_mqx_uint)Device.IOBASE.Output2) & OUT2E_OUT3_RAS_MASK)<<OUT2E_OUT3_RAS_LSHIFT);
		GPIOE_PDOR = (out & OUTE_MASK);
	
		
		if(Device.IOBASE.Out0_10V > MAX_DAC_OUT) Device.IOBASE.Out0_10V = MAX_DAC_OUT;
		out = Device.IOBASE.Out0_10V*DAC_FULLSCALE;
		out /= MAX_DAC_OUT;
		DAC0_DAT0L = lobyte(out);
		DAC0_DAT0H = hibyte(out);
	
		if((gVar.Timer5ms % SPEED_CONTROL_TIME) == 0)
			{
			ClosedLoop(MOTOR1);
			ClosedLoop(MOTOR2);
			}
		
		if((Device.IOBASE.Config[MOTOR1] & CLOSED_LOOP_MASK)==0)
			Device.IOBASE.PWM_Motor[MOTOR1] = Device.IOBASE.SetPWM_Motor[MOTOR1];
	
		if(Device.IOBASE.PWM_Motor[MOTOR1] > MAX_PWM_MOT) Device.IOBASE.PWM_Motor[MOTOR1] = MAX_PWM_MOT;
		out = Device.IOBASE.PWM_Motor[MOTOR1] * FTM1_MOD;
		out /= MAX_PWM_MOT;
		FTM1_C0V = out;
	
		if((Device.IOBASE.Config[MOTOR2] & CLOSED_LOOP_MASK)==0)
			Device.IOBASE.PWM_Motor[MOTOR2] = Device.IOBASE.SetPWM_Motor[MOTOR2];
		
		if(Device.IOBASE.PWM_Motor[MOTOR2] > MAX_PWM_MOT) Device.IOBASE.PWM_Motor[MOTOR2] = MAX_PWM_MOT;
		out = Device.IOBASE.PWM_Motor[MOTOR2]* FTM1_MOD;
		out /= MAX_PWM_MOT;
		FTM1_C1V = out;
		}
	
}

_mqx_uint WDogHandler(void)
{
	_time_get_ticks(&gVar.Timer[1]);
	if(gVar.Timer[1].TICKS[0] != gVar.Timer[0].TICKS[0])
		{
		_time_get_ticks(&gVar.Timer[0]);
		gVar.Timer5ms++;
		}
	else return 0;

	if((gVar.Timer5ms % WDOG_DCTIME) == 0)
		if((DigIn_DIP2 == 0) || ((DigIn_DIP1) && (DigIn_DIP2)))
			WDOG_Out_Toggle;

	if((gVar.Timer5ms % HAPPYLED_DCTIME) == 0)
		HappyLed_Toggle;

#if 0
	if((gVar.Timer5ms - gVar.ftmo_isr_ptr->Timer5ms[TACHO2])>MAX_TACHO_TIME) Device.Tacho[MOTOR2] = 0;
	if((gVar.Timer5ms - gVar.ftmo_isr_ptr->Timer5ms[TACHO1])>MAX_TACHO_TIME) Device.Tacho[MOTOR1] = 0;
	if((gVar.Timer5ms - gVar.ftmo_isr_ptr->Timer5ms[ANEMDIG1])>MAX_ANEMDIG_TIME) Device.AnemDig[MOTOR1] = 0;
	if((gVar.Timer5ms - gVar.ftmo_isr_ptr->Timer5ms[ANEMDIG2])>MAX_ANEMDIG_TIME) Device.AnemDig[MOTOR2] = 0;

#endif
	
	return 1;
}

enum {SASH_STOP = 0,SASH_MOVING_UP,SASH_MOVING_DOWN};

void SashPosition(void)
{
static _mqx_uint SashStatus = SASH_STOP;

	if(Device.IOBASE.Command & COMM_SASH_RESET)
		{
		clrbit(Device.IOBASE.Command,(COMM_SASH_GOTO_POSITION | COMM_SASH_RESET));
		goto SASH_END;
		}

	if((gVar.Timer5ms - gVar.CommTimer) > COMM_TIMEOUT) goto SASH_END;

	if(Device.IOBASE.Command & COMM_SASH_GOTO_POSITION)
		{
		setbit(Device.IOBASE.Status,COMM_SASH_GOTO_POSITION);
		switch(SashStatus)
			{
			case SASH_STOP:
				if(Device.IOBASE.SashPosition < Device.IOBASE.Parameter)
					{
					if(DigOut_SASH_DOWNISON) goto SASH_END;
					DigOut_SASH_UP;
					SashStatus = SASH_MOVING_UP;
					}
				else
					{
					if(DigOut_SASH_UPISON) goto SASH_END;
					DigOut_SASH_DOWN;
					SashStatus = SASH_MOVING_DOWN;
					}
				break;
			case SASH_MOVING_UP:
				if(Device.IOBASE.SashPosition < Device.IOBASE.Parameter)
					{
					if(DigOut_SASH_DOWNISON) goto SASH_END;
					DigOut_SASH_UP;
					}
				else goto SASH_END;
				break;
			case SASH_MOVING_DOWN:
				if(Device.IOBASE.SashPosition > Device.IOBASE.Parameter)
					{
					if(DigOut_SASH_UPISON) goto SASH_END;
					DigOut_SASH_DOWN;
					}
				else
					{
					SASH_END:
					DigOut_SASH_OFF;
					SashStatus = SASH_STOP;
					clrbit(Device.IOBASE.Command,COMM_SASH_GOTO_POSITION);
					}
				break;
			}
		}
	else clrbit(Device.IOBASE.Status,COMM_SASH_GOTO_POSITION);

}


#define SDA_PIN			PIN14
#define SCL_PIN			PIN15

#define SDADirOut		setbit(GPIOC_PDDR,SDA_PIN)
#define SDADirIn		clrbit(GPIOC_PDDR,SDA_PIN)
#define SDAHi			setbit(GPIOC_PSOR,SDA_PIN)
#define SDALo			setbit(GPIOC_PCOR,SDA_PIN)
#define SDAState		((GPIOC_PDIR & SDA_PIN)?1:0)
#define SCLHi			setbit(GPIOC_PSOR,SCL_PIN)
#define SCLLo			setbit(GPIOC_PCOR,SCL_PIN)
#define SHTInit			{PORTC_PCR14 = PORT_PCR_MUX(1)|PORT_PCR_ODE_MASK|PORT_PCR_PE_MASK|PORT_PCR_PS_MASK;\
						PORTC_PCR15 = PORT_PCR_MUX(1)|PORT_PCR_ODE_MASK|PORT_PCR_PE_MASK|PORT_PCR_PS_MASK;\
						setbit(GPIOC_PDDR,SCL_PIN);\
						SDAHi; SCLHi; SDADirOut;}


#define SHT_DELAY_TIME 100 // 500 ms

enum {SHT_INIT = 0, SHT_WAIT, SHT_ON};

_mqx_uint SHT_Status = SHT_INIT;

void SHT_Handler(void)
{
	static _mqx_uint SHTCommTimer;

	switch(SHT_Status)
	{
	case SHT_INIT:
		SHTCommTimer = gVar.Timer5ms;
		SHT_Status = SHT_WAIT;
		break;
	case SHT_WAIT:
		if((gVar.Timer5ms - SHTCommTimer) < SHT_DELAY_TIME) break;
		SHTCommTimer = gVar.Timer5ms;
		SHT_Status = SHT_ON;
	case SHT_ON:
		if((gVar.Timer5ms - SHTCommTimer) < 2) break;
		SHT_Read();
		SHTCommTimer = gVar.Timer5ms;
		break;
	}
}


enum {SHT_HUMI = 0,SHT_TEMP};

enum {SHT_START = 0,
		SHT_SDA_LO_00,SHT_SCL_LO_00,
		SHT_SCL_HI_00,SHT_SDA_HI_00,
		SHT_SCL_LO_01,SHT_SDA_LO_01,
		SHT_SCL_HI_10,SHT_SCL_LO_10,
		SHT_SCL_HI_11,SHT_SCL_LO_11,
		SHT_SCL_HI_12,SHT_SCL_LO_12,
		SHT_SCL_HI_13,SHT_SCL_LO_13,
		SHT_SCL_HI_14,SHT_SCL_LO_14_SDA_01,
		SHT_SCL_HI_15,SHT_SCL_LO_15_SDA_02,
		SHT_SCL_HI_16,SHT_SCL_LO_16_SDA_HI,
		SHT_SCL_HI_17,SHT_SCL_LO_17_DIR_IN,
		SHT_SDA_READ_HI_18,SHT_SCL_LO_18_END,
		SHT_SCLR_HI_00,
		SHT_SCLR_LO_01,SHT_SCLR_HI_01,
		SHT_SCLR_LO_02,SHT_SCLR_HI_02,
		SHT_SCLR_LO_03,SHT_SCLR_HI_03,
		SHT_SCLR_LO_04,SHT_SCLR_HI_04,
		SHT_SCLR_LO_05,SHT_SCLR_HI_05,
		SHT_SCLR_LO_06,SHT_SCLR_HI_06,
		SHT_SCLR_LO_07,SHT_SCLR_HI_07,
		SHT_SCLR_LO_08_SDA_LO_DIR_OUT,
		SHT_SCLR_HI_08,
		SHT_SCLR_LO_09_DIR_IN,
		SHT_SCLR_HI_10,
		SHT_SCLR_LO_11,SHT_SCLR_HI_11,
		SHT_SCLR_LO_12,SHT_SCLR_HI_12,
		SHT_SCLR_LO_13,SHT_SCLR_HI_13,
		SHT_SCLR_LO_14,SHT_SCLR_HI_14,
		SHT_SCLR_LO_15,SHT_SCLR_HI_15,
		SHT_SCLR_LO_16,SHT_SCLR_HI_16,
		SHT_SCLR_LO_17,SHT_SCLR_HI_17,
		SHT_SCLR_LO_18_SDA_HI_DIR_OUT,
		SHT_SCLR_HI_18,SHT_SCLR_LO_19,
		SHT_RESTART_00,
		SHT_RST_SCL_HI_00,SHT_RST_SCL_LO_00,
		SHT_RST_SCL_HI_01,SHT_RST_SCL_LO_01,
		SHT_RST_SCL_HI_02,SHT_RST_SCL_LO_02,
		SHT_RST_SCL_HI_03,SHT_RST_SCL_LO_03,
		SHT_RST_SCL_HI_04,SHT_RST_SCL_LO_04,
		SHT_RST_SCL_HI_05,SHT_RST_SCL_LO_05,
		SHT_RST_SCL_HI_06,SHT_RST_SCL_LO_06,
		SHT_RST_SCL_HI_07,SHT_RST_SCL_LO_07,
		SHT_RST_SCL_HI_08,SHT_RST_SCL_LO_08,
		SHT_RST_SCL_HI_09,SHT_RST_SCL_LO_09_END,
		SHT_RESTART_01,
		};

#define C1 4.0;
#define C2 0.0405
#define C3 0.0000028
#define D1 39.63
#define D2 0.01

void SHT_Read(void)
{
uint32 u2;
float f,f2;

switch(gVar.E2.Status)
	{
	case SHT_START:case SHT_RESTART_00:case SHT_RESTART_01:
		SHTInit;							//Disable I2C, pins setup
		gVar.E2.Data = 0;
		if(gVar.E2.Meas == SHT_TEMP) gVar.E2.Meas = SHT_HUMI;
		else gVar.E2.Meas = SHT_TEMP;
		gVar.E2.Status = SHT_SDA_LO_00;
		break;
	case SHT_SCL_LO_00:case SHT_SCL_LO_01:case SHT_SCL_LO_10:case SHT_SCL_LO_11:
	case SHT_SCL_LO_12:case SHT_SCL_LO_13:
	case SHT_SCLR_LO_01:case SHT_SCLR_LO_02:case SHT_SCLR_LO_03:
	case SHT_SCLR_LO_04:case SHT_SCLR_LO_05:case SHT_SCLR_LO_06:case SHT_SCLR_LO_07:
	case SHT_SCLR_LO_11:case SHT_SCLR_LO_12:case SHT_SCLR_LO_13:
	case SHT_SCLR_LO_14:case SHT_SCLR_LO_15:case SHT_SCLR_LO_16:case SHT_SCLR_LO_17:
	case SHT_SCLR_LO_19:	
	case SHT_SCLR_LO_08_SDA_LO_DIR_OUT:		
	case SHT_SCLR_LO_18_SDA_HI_DIR_OUT:
		if(gVar.E2.Status >= SHT_SCLR_LO_11)
			{
			if(SDAState)
				gVar.E2.Data |= (PIN7>>((gVar.E2.Status-SHT_SCLR_LO_11)/2));
			}
		else if(gVar.E2.Status >= SHT_SCLR_LO_01)
			{
			if(SDAState)
				gVar.E2.Data |= (PIN15>>((gVar.E2.Status-SHT_SCLR_LO_01)/2));
			}
		SCLLo;
		if(gVar.E2.Status == SHT_SCLR_LO_08_SDA_LO_DIR_OUT)
			{
			SDALo;
			SDADirOut;
			}
		else if(gVar.E2.Status == SHT_SCLR_LO_18_SDA_HI_DIR_OUT)
			{
			f = (float)gVar.E2.Data;	
			if(gVar.E2.Meas == SHT_TEMP)
				{
				f*=D2;
				f-=D1;
				f*=100;
				if(gVar.BIOC36Selection) Device.BIOC36.Temperature=(uint16)f;
				else Device.IOBASE.Temperature=(uint16)f;
				}
			else
				{
				f*=C2;
				f-=C1;
				u2=((uint32)gVar.E2.Data)*((uint32)gVar.E2.Data);
				f2=(float)u2;
				f2*=C3;
				f-=f2;
				f*=100;
				if(gVar.BIOC36Selection) Device.BIOC36.Humidity=(uint16)f;
				else Device.IOBASE.Humidity=(uint16)f;
				}
			SDAHi;
			SDADirOut;
			}
		goto NEXT;
	case SHT_SCLR_LO_09_DIR_IN:
		SCLLo;
		SDADirIn;
		goto NEXT;
	case SHT_SCL_LO_14_SDA_01:	
		SCLLo;
		if(gVar.E2.Meas == SHT_TEMP) SDALo;
		else SDAHi;
		goto NEXT;
	case SHT_SCL_LO_15_SDA_02:
		SCLLo;
		if(gVar.E2.Meas == SHT_TEMP) SDAHi;
		else SDALo;
		goto NEXT;
	case SHT_SCL_LO_16_SDA_HI:
		SCLLo;
		SDAHi; goto NEXT;
	case SHT_SCL_LO_17_DIR_IN:
		SCLLo;
		SDADirIn;
		goto NEXT;
	case SHT_SDA_READ_HI_18:
		if(SDAState)
			{
			SHTInit;							//Disable I2C, pins setup
			gVar.E2.Status = SHT_RST_SCL_HI_00;
			if(gVar.BIOC36Selection)
				{
				Device.BIOC36.Temperature=0;	
				Device.BIOC36.Humidity=0;	
				}
			else
				{
				Device.IOBASE.Temperature=0;	
				Device.IOBASE.Humidity=0;
				}

			//Device.Error[SLAVE_COM].SHT=1;
			break;
			}
		else SCLHi; goto NEXT;
	case SHT_SCL_LO_18_END:case SHT_RST_SCL_LO_09_END:
		SCLLo;
		SDADirIn;
		SHT_Status = SHT_INIT;
//		DisableE2ReadTimer;
//		DisableE2ReadTimer_TIE;
		goto NEXT;
	case SHT_SCL_HI_00:case SHT_SCL_HI_10:case SHT_SCL_HI_11:case SHT_SCL_HI_12:
	case SHT_SCL_HI_13:case SHT_SCL_HI_14:case SHT_SCL_HI_15:case SHT_SCL_HI_16:
	case SHT_SCL_HI_17:
	case SHT_SCLR_HI_00:case SHT_SCLR_HI_01:case SHT_SCLR_HI_02:case SHT_SCLR_HI_03:
	case SHT_SCLR_HI_04:case SHT_SCLR_HI_05:case SHT_SCLR_HI_06:case SHT_SCLR_HI_07:
	case SHT_SCLR_HI_08:
	case SHT_SCLR_HI_10:case SHT_SCLR_HI_11:case SHT_SCLR_HI_12:case SHT_SCLR_HI_13:
	case SHT_SCLR_HI_14:case SHT_SCLR_HI_15:case SHT_SCLR_HI_16:case SHT_SCLR_HI_17:
	case SHT_SCLR_HI_18:
		SCLHi; goto NEXT;
	case SHT_SDA_LO_00:case SHT_SDA_LO_01:
		SDALo; goto NEXT;
	case SHT_SDA_HI_00:
		SDAHi; goto NEXT;
	case SHT_RST_SCL_HI_00:case SHT_RST_SCL_HI_01:case SHT_RST_SCL_HI_02:case SHT_RST_SCL_HI_03:
	case SHT_RST_SCL_HI_04:case SHT_RST_SCL_HI_05:case SHT_RST_SCL_HI_06:case SHT_RST_SCL_HI_07:	
	case SHT_RST_SCL_HI_08:case SHT_RST_SCL_HI_09:
		SCLHi; goto NEXT;
	case SHT_RST_SCL_LO_00:case SHT_RST_SCL_LO_01:case SHT_RST_SCL_LO_02:case SHT_RST_SCL_LO_03:
	case SHT_RST_SCL_LO_04:case SHT_RST_SCL_LO_05:case SHT_RST_SCL_LO_06:case SHT_RST_SCL_LO_07:	
	case SHT_RST_SCL_LO_08:
		SCLLo;
		NEXT:
		gVar.E2.Status++;
		break;
	default:
		gVar.E2.Status = SHT_START;
	}

}
