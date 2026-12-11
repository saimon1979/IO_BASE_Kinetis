/*
 * Def.h
 *
 *  Created on: Feb 13, 2014
 *      Author: CampaniM
 */

#ifndef DEF_H_
#define DEF_H_

#include "MFS_USB.h"
#include "pid.h"
#include "gflib.h"

//#define PASSBOX_VER		1
#define BIO_C36_VER     1

#define PIN0			0x00000001
#define PIN1			0x00000002
#define PIN2			0x00000004
#define PIN3			0x00000008
#define PIN4			0x00000010
#define PIN5			0x00000020
#define PIN6			0x00000040
#define PIN7			0x00000080
#define PIN8			0x00000100
#define PIN9			0x00000200
#define PIN10			0x00000400
#define PIN11			0x00000800
#define PIN12			0x00001000
#define PIN13			0x00002000
#define PIN14			0x00004000
#define PIN15			0x00008000
#define PIN16			0x00010000
#define PIN17			0x00020000
#define PIN18			0x00040000
#define PIN19			0x00080000
#define PIN20			0x00100000
#define PIN21			0x00200000
#define PIN22			0x00400000
#define PIN23			0x00800000
#define PIN24			0x01000000
#define PIN25			0x02000000
#define PIN26			0x04000000
#define PIN27			0x08000000
#define PIN28			0x10000000
#define PIN29			0x20000000
#define PIN30			0x40000000
#define PIN31			0x80000000

#define setbit(data,mask)		data |= (mask)
#define clrbit(data,mask)		data &= (~mask)
#define lobyte(word) 			(char)(word & 0xff)
#define hibyte(word) 			(char)(word>>8)
#define mkword(hi,lo) 			(_mqx_uint)((hi<<8)|lo)

#define N_REGISTERS 			(0x34)	//(0X2B)	

#define BUFSIZE 				(0x150)	//(N_REGISTERS*2+10)	//Lascio il numero maggiore di registri tra le due versioni BIOC36 e IOBASE così il buffer è sufficiente
#define FRAMESIZE 				(BUFSIZE+2)
#define FRAMEEND 				(FRAMESIZE-1)
#define READCOMM 				0x03
#define WRITECOMM 				0x10
#define BUFREAD 				1
#define BUFWRITE 				5
#define TEMP_BUFSIZE 			BUFSIZE

#define MODBUSERRMASK 			0x0f
#define MYTIKS_1msDELAY			72000 		//sys_clk = 72000000 tick_clk = 200Hz(5ms) -> 1tick = 360000 uticks -> 1ms = 360000/5 = 72000
#define HWTICKS_1TICK			360000			
#define WDOG_DCTIME				20			//20* tick (5ms) 100ms
#define HAPPYLED_DCTIME			100			//100* tick (5ms) 500ms
#define SPEED_CONTROL_TIME		400			//400* tick (5ms) 2000ms
#define COMM_TIMEOUT			200			//200* tick (5ms) 500ms

#define FTM0_FREQUENCY			281250L		//36MHz / 128
#define FTM0_FREQUENCY_X10		2812500L

#define FLASHBASEADD    		(unsigned const char*) 0x1800
#define FLASHBASE 				0x1800
#define EEBASEADD 				0x200
#define HLEV_EEBASEADD 			0x400

#define EnableFTM0Int   		NVICISER1 |= NVIC_ISER_SETENA(0x40000000);                                                   

#define WDOG_InitPIN			GPIOB_PDDR	|= PIN11;
#define WDOG_Out_Toggle			GPIOB_PTOR = PIN11
#define HappyLed_Toggle			GPIOB_PTOR = PIN16
#define DBG_Led3_On				GPIOB_PCOR = PIN16
#define DBG_Led3_Off			GPIOB_PSOR = PIN16

#define WDOG_DBG_LED_PINS		(PIN11|PIN16)

#define INB_INLOW_NPN_MASK		(PIN0|PIN1)
#define INB_INLOW_PNP_MASK		(PIN2|PIN3)
#define INB_INLOW_MASK			(INB_INLOW_NPN_MASK|INB_INLOW_PNP_MASK)
#define INB_INHI_MASK			(PIN9|PIN10)
#define INB_DIP_DOOR_MASK		(PIN20|PIN21|PIN22|PIN23)
#define INB_DIP_MASK			(PIN20|PIN21|PIN22)	//Passbox
#define INB_MASK				(INB_INLOW_MASK|INB_INHI_MASK|INB_DIP_DOOR_MASK)

#define INB_INLOW_RSHIFT		0
#define INB_INHI_RSHIFT			5
#define INB_DIP_DOOR_RSHIFT		14
#define INB_DIP_RSHIFT			20					//Passbox

#define BIOC36_SELECTION		0x00000001

#define IN0_NPN					PIN0
#define IN1_NPN					PIN1
#define IN2_PNP					PIN2
#define IN3_PNP					PIN3
#define IN4_PNP					PIN4
#define IN5_PNP					PIN5
#define IN_DIP1					PIN8
#define IN_DIP2					PIN7
#define IN_DIP3					PIN6
#define IN_DOOR_CLOSED			PIN9

#define DigIn0_NPN				(Device.IOBASE.Input & IN0_NPN)
#define DigIn1_NPN				(Device.IOBASE.Input & IN1_NPN)
#define DigIn2_PNP				(Device.IOBASE.Input & IN2_PNP)
#define DigIn3_PNP				(Device.IOBASE.Input & IN3_PNP)
#define DigIn4_PNP				(Device.IOBASE.Input & IN4_PNP)
#define DigIn5_PNP				(Device.IOBASE.Input & IN5_PNP)
#define DigIn_DIP1				(Device.IOBASE.Input & IN_DIP1)
#define DigIn_DIP2				(Device.IOBASE.Input & IN_DIP2)
#define DigIn_DIP3				(Device.IOBASE.Input & IN_DIP3)
#define DigIn_DoorClosed		(Device.IOBASE.Input & IN_DOOR_CLOSED)

#define OUTB_RL8_RL9_MASK		(PIN17|PIN19)
#define OUTB_RL1_MASK			PIN18
#define OUTB_MASK				(OUTB_RL8_RL9_MASK|OUTB_RL1_MASK|WDOG_DBG_LED_PINS)

#define OUT1C_EN_RAS_PWR		PIN9
#define OUT1C_RL567_MASK		(PIN10|PIN11|PIN12)

#define OUTC_EN_RAS_PWR			PIN10
#define OUTC_RL567_MASK			(PIN11|PIN12|PIN13)
#define OUTC_MASK				(OUTC_EN_RAS_PWR|OUTC_RL567_MASK)

#define OUT1C_RL567_MASK		(PIN10|PIN11|PIN12)

#define OUT1C_EN_RAS_PWR_LSHIFT	1
#define OUT1C_RL567_LSHIFT		1

#define DigOut_EN_RAS_PWR_On	setbit(Device.IOBASE.Output1,PIN9)
#define DigOut_EN_RAS_PWR_Off	clrbit(Device.IOBASE.Output1,PIN9)
#define DigOut_EVGas_On			setbit(Device.IOBASE.Output1,PIN12)
#define DigOut_EVGas_Off		clrbit(Device.IOBASE.Output1,PIN12)
#define DigOut_LifterUp_On		setbit(Device.IOBASE.Output1,PIN11)
#define DigOut_LifterUp_Off		clrbit(Device.IOBASE.Output1,PIN11)
#define DigOut_LifterDown_On	setbit(Device.IOBASE.Output1,PIN10)
#define DigOut_LifterDown_Off	clrbit(Device.IOBASE.Output1,PIN10)

#define INC_RAW_MASK			(PIN14|PIN15)
#define INC_MASK				INC_RAW_MASK

#define INC_RAW_RSHIFT			4

#define IN_RAW0					PIN10
#define IN_RAW1					PIN11

#define DigInRAW0				(Device.IOBASE.Input & IN_RAW0)
#define DigInRAW1				(Device.IOBASE.Input & IN_RAW1)

#define IN_MASK					0x03ff		//Prima era 0x0fff - eliminati BIT 10-11 ROW

#define OUTD_RL34_MASK			(PIN0|PIN1)
#define OUTD_RL012_MASK			(PIN5|PIN6|PIN7)
#define OUTD_MASK				(OUTD_RL34_MASK|OUTD_RL012_MASK)

#define OUTE_BUZZ_MASK			PIN2
#define OUTE_OUT012_MASK		(PIN4|PIN5|PIN6)
#define OUTE_OUT3_RAS_MASK		(PIN24|PIN25|PIN26)
#define OUTE_MASK				(OUTE_BUZZ_MASK|OUTE_OUT012_MASK|OUTE_OUT3_RAS_MASK)

#define OUT2D_RL34_MASK			(PIN0|PIN1)
#define OUT2E_BUZZ_MASK			PIN2
#define OUT2D_RL02_MASK			(PIN3|PIN5)
#define OUT2D_RL0_MASK			PIN5
#define OUT2D_RL2_MASK			PIN3
#define OUT2B_RL1_MASK			PIN4
#define OUT_HEATER_PIN			PIN5
#define OUT2E_OUT012_MASK		(PIN6|PIN7|PIN8)
#define OUT2E_OUT3_RAS_MASK		(PIN9|PIN10|PIN11)
#define OUT2B_OUT_RL8_RL9_MASK	(PIN12|PIN14)

#define OUT2D_RL34_LSHIFT		0
#define OUT2E_BUZZ_LSHIFT		0
#define OUT2D_RL02_LSHIFT		2
#define OUT2B_RL1_LSHIFT		14
#define OUT2E_OUT012_RSHIFT		2
#define OUT2E_OUT3_RAS_LSHIFT	15
#define OUT2B_OUT_RL8_RL9_LSHIFT	5

#define DigOut_ACLine_On		setbit(Device.IOBASE.Output2,PIN0)
#define DigOut_ACLine_Off		clrbit(Device.IOBASE.Output2,PIN0)
#define DigOut_UVLamp_On		setbit(Device.IOBASE.Output2,PIN1)
#define DigOut_UVLamp_Off		clrbit(Device.IOBASE.Output2,PIN1)
#define DigOut_Buzzer_On		setbit(Device.IOBASE.Output2,PIN2)
#define DigOut_Buzzer_Off		clrbit(Device.IOBASE.Output2,PIN2)
#define DigOut_WorkLight_On		setbit(Device.IOBASE.Output2,PIN5)
#define DigOut_WorkLight_Off	clrbit(Device.IOBASE.Output2,PIN5)
//#define DigOut_Alarm_BMS2_On	setbit(Device.IOBASE.Output2,PIN4)
//#define DigOut_Alarm_BMS2_Off	clrbit(Device.IOBASE.Output2,PIN4)
//#define DigOut_Alarm_BMS1_On	setbit(Device.IOBASE.Output2,PIN5)
//#define DigOut_Alarm_BMS1_Off	clrbit(Device.IOBASE.Output2,PIN5)
#define DigOut_OUT_On(i)		setbit(Device.IOBASE.Output2,(PIN6<<i))
#define DigOut_OUT_Off(i)		clrbit(Device.IOBASE.Output2,(PIN6<<i))
#define DigOut_RAS1_On			setbit(Device.IOBASE.Output2,PIN11)
#define DigOut_RAS1_Off			clrbit(Device.IOBASE.Output2,PIN11)
#define DigOut_RAS2_On			setbit(Device.IOBASE.Output2,PIN10)
#define DigOut_RAS2_Off			clrbit(Device.IOBASE.Output2,PIN10)
#define DigOut_SASH_UP			setbit(Device.IOBASE.Output2,PIN12)
#define DigOut_SASH_DOWN		setbit(Device.IOBASE.Output2,PIN14)
#define DigOut_SASH_OFF			clrbit(Device.IOBASE.Output2,(PIN12|PIN14))
#define DigOut_SASH_UPISON		(Device.IOBASE.Output2 & PIN12)
#define DigOut_SASH_DOWNISON	(Device.IOBASE.Output2 & PIN14)

#define DigOut_SAFEMATEQ_SASH_UP			setbit(gVar.Output2,PIN3)
#define DigOut_SAFEMATEQ_SASH_DOWN			setbit(gVar.Output2,PIN1)
#define DigOut_SAFEMATEQ_SASH_UP_OFF		clrbit(gVar.Output2,PIN3)
#define DigOut_SAFEMATEQ_SASH_DOWN_OFF		clrbit(gVar.Output2,PIN1)
#define DigOut_SAFEMATEQ_SASH_UPISON		(Device.IOBASE.Output2 & PIN3)
#define DigOut_SAFEMATEQ_SASH_DOWNISON		(Device.IOBASE.Output2 & PIN1)

#define DigOut_Heater_On		setbit(Device.IOBASE.Output2,PIN3)		//Nuovo OUT Riscaldatore
#define DigOut_Heater_Off		clrbit(Device.IOBASE.Output2,PIN3)		//Nuovo OUT Riscaldatore

#define ADCSTOPPED				ADC_SC1_ADCH_MASK
#define ADCCH_ANEM1				0
#define ADCCH_ANEM2				1
#define ADCCH_AN3				3

#define StartADC_ANEM1			ADC0_SC1A = ADCCH_ANEM1
#define StartADC_ANEM2			ADC0_SC1A = ADCCH_ANEM2
#define StartADC_AN3			ADC0_SC1A = ADCCH_AN3

#define ADC_ANEMComplete		(ADC0_SC1A & (ADC_SC1_COCO_MASK))
#define ADC_ANEMChannel			(ADC0_SC1A & (ADC_SC1_ADCH_MASK))

#define ADCCH_SASH				1

#define StartADC_SASH			ADC1_SC1A = ADCCH_SASH

#define ADC_SASHComplete		(ADC1_SC1A & (ADC_SC1_COCO_MASK))
#define ADC_SASHChannel			(ADC1_SC1A & (ADC_SC1_ADCH_MASK))

#define ADC_MEANSIZE			100
#define ADC_FULLSCALE			0xffff

#define VREF 					3000L
#define ANEM_ANALOG_FSCALE		5000L

#define DAC_FULLSCALE			0x0fff

#define MAX_SPEED				0xffff

#define MAX_PWM_MOT				10000
#define MAX_DAC_OUT				10000

#define CLOSED_LOOP_MASK		0x0001
#define UPDATE_PID_MASK			0x0002
#define ANEM_DIG_MASK			0x0004
#define MAIN_ACH_FAN			0x0008
#define CLOSED_LOOP_SPECIAL_MODE_MASK	0x0010		//Mod. per ISOTECH P - Prova per funzionamento con accensione da vetro chiuso

#define ANEM_DIG_MEANSIZE		100		//1000	//100 //Modificato in versione 

#define MAX_FTM0_TIME			40		//*5ms = 200ms

#define T4_APP_MODE				0x42
#define T4_ENTER_BOOT_MODE		0x5A
#define T4_BOOT_MODE_ACK		0xA5
#define T4_ENTER_IDLE_MODE		0x88
#define T4_EXIT_IDLE_MODE		0x88
#define T4_TEST_COMMAND_ADD		0x27
#define IOEXP_BOOT_ADD			0x00

#define COMM_SASH_GOTO_POSITION		0x0001
#define COMM_SASH_RESET				0x0002

enum {ACH_PID=0,PRESS_PID,TEMP_PID,N_PID};

enum {MOTOR1=0,MOTOR2,N_MOTORS};

enum {TACHO1=0,TACHO2,ANEMDIG1,ANEMDIG2,FTM0_DIGIN};

#define DIG_SAMPLE_FILTER		2	//10ms

enum {SLAVE_COM=0,MASTER_COM,ATMEL_COM,PASSBOX_COM,REMOTE_COM,N_COM};	//Mod Passbox

#define IO_BASE_MDODBUS_ADD	1
#define IO_EXP_MDODBUS_ADD	2
#define T4_MDODBUS_ADD		3
#define IO_BASE_PASSBOX_MDODBUS_ADD		4								//Mod Passbox

typedef struct FTM0_isr_struct
{
	int_16 FTM0_Counter[FTM0_DIGIN];
	_mqx_uint Timer5ms[FTM0_DIGIN];
} FTM0_ISR_STRUCT, _PTR_ FTM0_ISR_STRUCT_PTR;

typedef struct task{
	char MasterComm;
	}task;

typedef struct flow{
	char NewData:1;
	char WaitEndofTx:1;
	char Reload:1;
	}flow;

typedef struct error{
	char CRC:1;
	char Comm:1;
	char Param:1;
	char CommToDev:1;
	}error;

typedef struct intflag{
	char Rx:1;
	char Frame:1;
	}intflag;

typedef struct device{
	union{
		struct{
			char BootMode;							//0x00L				R
			char SWVers;							//0x00H				R
			error Error0[N_COM-1];					//0x01				R
			uint_16 Input;							//0x03				R
			uint_16 AnemAnalog[N_MOTORS];			//0x04	//0x05		R
			uint_16 AnemDig[N_MOTORS];				//0x06	//0x07		R
			uint_16 Tacho[N_MOTORS];				//0x08	//0x09		R
			uint_16 Flow[N_MOTORS];					//0x0A	//0x0B		R
			uint_16 PWM_Motor[N_MOTORS];			//0x0C	//0x0D		R
			uint_16 SashPosition;					//0x0E				R
			uint_16 HeaterStatus;					//0x0F				R
			uint_16 Output1;						//0x10				R/W
			uint_16 Output2;						//0x11				R/W
			uint_16 Out0_10V;						//0x12				R/W
			uint_16 SetPWM_Motor[N_MOTORS];			//0x13 //0x14		R/W
			uint_16 Config[N_PID];					//0x15 //0x16	//0x17	R/W
			uint_16 Setpoint[N_PID];				//0x18 //0x19	//0x1A	R/W
			struct {
				uint_16 P;							//0x1B	//0x1E	//0x21	R/W
				uint_16 I;							//0x1C	//0x1F	//0x22	R/W
				uint_16 D;							//0x1D	//0x20	//0x23	R/W
				}PID[N_PID];
			uint_16 Temp_PID_TC;					//0x24				R/W
			uint_16 AnalogAN3;						//0x25				R
			uint_16 Temperature;					//0x26				R
			uint_16 Humidity;						//0x27				R
			error Error[N_COM];						//0x28/29/2A		R
			}BIOC36;								//N_REGISTERS = 0x2B	
		struct{	
			char BootMode;							//0x00L				R
			char SWVers;							//0x00H				R
			error Error0[N_COM-1];					//0x01				R
			uint_16 Input;							//0x03				R
			uint_16 AnemAnalog[N_MOTORS];			//0x04	//0x05		R
			uint_16 AnemDig[N_MOTORS];				//0x06	//0x07		R
			uint_16 Tacho[N_MOTORS];				//0x08	//0x09		R
			uint_16 Flow[N_MOTORS];					//0x0A	//0x0B		R
			uint_16 PWM_Motor[N_MOTORS];			//0x0C	//0x0D		R
			uint_16 SashPosition;					//0x0E				R
			uint_16 Status;							//0x0F				R
			uint_16 Output1;						//0x10				R/W
			uint_16 Output2;						//0x11				R/W
			uint_16 Out0_10V;						//0x12				R/W
			uint_16 SetPWM_Motor[N_MOTORS];			//0x13 //0x14		R/W
			uint_16 Config[N_MOTORS];				//0x15 //0x16		R/W
			uint_16 Setpoint[N_MOTORS];				//0x17 //0x18		R/W
			struct {
				uint_16 P;							//0x19	//0x1C		R/W
				uint_16 I;							//0x1A	//0x1D		R/W
				uint_16 D;							//0x1B	//0x1E		R/W
				}PID[N_MOTORS];
			uint_16 Command;						//0x1F				R/W
			uint_16 Parameter;						//0x20				R/W
			uint_16 IOBaseInfoRead;					//0x21				R/W
			uint_16 IOBaseInfoWrite;				//0x22				R/W
			uint_16 AnalogAN3;						//0x23				R
			uint_16 Temperature;					//0x24				R
			uint_16 Humidity;						//0x25				R
			error Error[N_COM];						//0x26/27/28		R
			struct{
				uint_16 Reg_Day;						//0x29			//Registro Giorno
				uint_16 Reg_Month;						//0x2A			//Registro Mese	
				uint_16 Reg_Year;						//0x2B			//Registro Anno
				uint_16 Reg_Hour;						//0x2C			//Registro Ora
				uint_16 Reg_Minutes;					//0x2D			//Registro Minuti
				uint_16 Reg_Seconds;					//0x2E			//Registro Secondi
				uint_16 Reg_OperativeMode;				//0x2F			//Registro MM
				uint_16 Reg_BAR_Flow;					//0x30			//Valore flusso BAR in m/s o ft/m * 100 
				uint_16 Reg_LAF_Flow;					//0x31			//Valore flusso LAF in m/s o ft/m * 100 
				uint_16 Reg_Outputs;					//0x32			//Valori uscite
				uint_16 Reg_Alarms;						//0x33			//Valore allarmi
				}SafemateInfo;	
			}IOBASE;								//N_REGISTERS = 0x34	//N_REGISTERS = 0x29
		};
	}device;
	
typedef struct frame{
	char Add;
	char Comm;
	char Data[BUFSIZE];
	}frame;

typedef struct rs485data{
	uint_16 ModBusAdd;
	uint_16 Status;
	char Buf485[TEMP_BUFSIZE];
	char* P_Buf485;
	char* FrameEnd;
	uint_16 NofTx;
	MQX_TICK_STRUCT Rs485_timer[2];
	frame Frame;
	}rs485data;

typedef struct iostr{
	_mqx_uint TempInput;
	_mqx_uint SampOk;
	_mqx_uint ADCSum[N_MOTORS];
	_mqx_uint ADCSumSASH;
	_mqx_uint ADCSumAN3;
	_mqx_uint DigSum[N_MOTORS];
	}iostr;

typedef struct{
	Frac32 f32vActual;
	Frac32 f32vCommand;
	Frac32 f32vRequired;
	Frac32 f32vRamp;
	Frac32 f32vError;
	GFLIB_RAMP_T gfRamp;
	GFLIB_CONTROLLER_PIAW_P_T gfPICtrlParams;
	Frac32 f32DutyCycle;
	}piCtrl;


typedef struct gvar{
	FTM0_ISR_STRUCT_PTR  ftmo_isr_ptr;
	MQX_TICK_STRUCT Timer[2];
	_mqx_uint Timer5ms;
	_mqx_uint CommTimer;
	struct PID_DATA pidData[N_PID];
	piCtrl pi[N_PID];
	uint_16	SlaveModBusAdd;
	struct
		{
		uint16 Meas;
		uint16 Status;
		uint16 Data;
		uint16 Check;
		uint16 Command;
		uint16 ReadStatus;
		uint16 Value;
		uint16 Counter;
		}E2;
	_mqx_uint TimerControlOnTemp;
	_mqx_uint TimerPIDTemp;
	uint16 DigOutHeaterOn;
	bool BIOC36Selection;
	uint16 NewSashStatus;
	uint16 OldSashStatus;
	uint16 PrevSashMovement;
	_mqx_uint TimerSashControl;
	uint16 Output2;
	}gvar;
	
#endif /* DEF_H_ */
