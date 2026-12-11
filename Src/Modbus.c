/**********************************************************************************************
*
*				T.E.M.A. S.p.A.
*  Progetto: Tecniplast ZB_IO
*  Supporto fisico: p.c.b. Tecniplast ZB_IO
*  Microprocessore: ATMega 64
*
*
*  Nome file: Modbus.c
*  Autore: MARCELLO CAMPANI
*
*  Data prima release:
*  Versione SW:1.00
*  Descrizione generale: Protocollo ModBus
*
***********************************************************************************************/

#include "MFS_USB.h"
#include "Def.h"

_mqx_uint Decode(_mqx_uint com);
void ExecuteComm(_mqx_uint com);
_mqx_uint CRC16(char* Pntr, _mqx_uint Num);
void ToDevice(char ModBusAdd, char Comm, _mqx_uint MemAdd, _mqx_uint NofReg);

extern task Task;
extern device Device;
extern rs485data Rs485Data[];
extern gvar gVar;
extern flow Flow[];

_mqx_uint Decode(_mqx_uint com)
{
_mqx_uint Execute=0;
char* FrameStart = (char*)&Rs485Data[com].Frame;
_mqx_uint CRCOut,CRCIn;
	
	if(gVar.BIOC36Selection)
		{
		if(Rs485Data[com].FrameEnd <= FrameStart)
			{
			Device.BIOC36.Error[com].CRC=1;
			return Execute;
			}
		CRCOut=CRC16(FrameStart,Rs485Data[com].FrameEnd-FrameStart-1);
		CRCIn=((*Rs485Data[com].FrameEnd<<8)|(*(Rs485Data[com].FrameEnd-1)));
		if(CRCOut==CRCIn)
			{
			Device.BIOC36.Error[com].CRC=0;
			
			if(((com==SLAVE_COM)||(com==ATMEL_COM)||(com==PASSBOX_COM)||(com==REMOTE_COM))&&(Rs485Data[com].Frame.Add==Rs485Data[com].ModBusAdd))	
				switch(Rs485Data[com].Frame.Comm)
					{
					case READCOMM:case WRITECOMM:
						Execute=1;
						Device.BIOC36.Error[com].Comm=0;
						break;
					default:
						Execute=0;
						Device.BIOC36.Error[com].Comm=1;
					}
			else Flow[com].NewData=1;
			}
		else Device.BIOC36.Error[com].CRC=1;
		}
	else
		{
		if(Rs485Data[com].FrameEnd <= FrameStart)
			{
			Device.IOBASE.Error[com].CRC=1;
			return Execute;
			}
		CRCOut=CRC16(FrameStart,Rs485Data[com].FrameEnd-FrameStart-1);
		CRCIn=((*Rs485Data[com].FrameEnd<<8)|(*(Rs485Data[com].FrameEnd-1)));
		if(CRCOut==CRCIn)
			{
			Device.IOBASE.Error[com].CRC=0;
			
			if(((com==SLAVE_COM)||(com==ATMEL_COM)||(com==PASSBOX_COM)||(com==REMOTE_COM))&&(Rs485Data[com].Frame.Add==Rs485Data[com].ModBusAdd))	
				switch(Rs485Data[com].Frame.Comm)
					{
					case READCOMM:case WRITECOMM:
						Execute=1;
						Device.IOBASE.Error[com].Comm=0;
						break;
					default:
						Execute=0;
						Device.IOBASE.Error[com].Comm=1;
					}
			else Flow[com].NewData=1;
			}
		else Device.IOBASE.Error[com].CRC=1;	
		}

	return Execute;
}

_mqx_uint CRC16(char* Pntr, _mqx_uint Num)
{
_mqx_uint CRC=0xffff;
_mqx_uint i, n;
char* Point;

	Point=Pntr;
	for(i=0;i<Num;i++)	//per ogni byte del messaggio effettua la divisione modulo-2 per il polinomio
		{
		CRC^=(*Point++);	//XOR byte basso CRC con byte messaggio in esame
		for(n=0;n<8;n++)	//divisione modulo-2 bit a bit
			{
			if(CRC&0x0001)		//bit meno significativo CRC 1
				{
				CRC>>=1;		//shift a destra del CRC
				CRC^=0xa001;		//XOR CRC con polinomio
				}
			else CRC>>=1;	//shift a destra del CRC
			}
		}
	return CRC;
}

#define RAM   0
#define EE    1
#define FLASH 2

void ExecuteComm(_mqx_uint com)
{
_mqx_uint Add,NofReg,NofBytes;
_mqx_uint i;
_mqx_uint CRC=RAM;
_mqx_uint NofTotalReg;
char* PFrame=(char*)&Rs485Data[com].Frame;
union point{
	char* Ram;
	unsigned const char* Flash;
	}Point;

	if(gVar.BIOC36Selection)
		{
		NofTotalReg = 0x2B;
		Device.BIOC36.Error[com].Param=0;
		Add=(Rs485Data[com].Frame.Data[0]<<8)|Rs485Data[com].Frame.Data[1];
		NofReg=(Rs485Data[com].Frame.Data[2]<<8)|Rs485Data[com].Frame.Data[3];
		NofBytes=NofReg*2;
		if(Add>=FLASHBASE)
			{
			if(NofReg>32) Device.BIOC36.Error[com].Param=1;
			else CRC=FLASH;
			}
		else if(Add>=EEBASEADD)
			{
			if(NofReg>32) Device.BIOC36.Error[com].Param=1;
			else CRC=EE;
			}
		else if((Add>=NofTotalReg)||(NofReg>(NofTotalReg-Add))) Device.BIOC36.Error[com].Param=1;
		if(Device.BIOC36.Error[com].Param==0)
			{
			switch(CRC)
				{
				case RAM: Point.Ram=(char*)&Device+Add*2; break;
				case FLASH: Point.Flash=FLASHBASEADD+Add-FLASHBASE; break;
				case EE: Add-=EEBASEADD;
				}
			//NofTxExec[com]=0;
			if(Rs485Data[com].Frame.Comm==WRITECOMM)
				{
				Rs485Data[com].NofTx = 8;
				if(NofBytes!=(Rs485Data[com].Frame.Data[4])) Device.BIOC36.Error[com].Param=1;
				else
					{
					//if(com) Tx485Enable2;		//Disabilita rx 485 e abilita tx (anticipata per fronte cambio dir)
					//else Tx485Enable;
					switch(CRC)
						{
						case RAM: for(i=0;i<NofBytes;i+=2)
							{
							*Point.Ram++=Rs485Data[com].Frame.Data[5+i+1];
							*Point.Ram++=Rs485Data[com].Frame.Data[5+i];
							}
							break;
						case FLASH: break;	//WritePage(Point.Flash,(unsigned short*)&Frame.Data[5]); break;
						case EE: break;	//for(i=0;i<NofBytes;i++) WriteEE(&Rs485Data[com].Frame.Data[5+i],Add*2+i); 
							//if(Add<HLEV_EEBASEADD) Flow[SLAVE_COM].Reload=1;
							//break;
						}
					}
				}
			if(Rs485Data[com].Frame.Comm==READCOMM)
				{
				//if(com) Tx485Enable2;		//Disabilita rx 485 e abilita tx (anticipata per fronte cambio dir)
				//else Tx485Enable;
				Rs485Data[com].NofTx = NofBytes+5;
				Rs485Data[com].Frame.Data[0] = NofBytes;
				switch(CRC)
					{
					case RAM:
						for(i=0;i<NofBytes;i+=2)
							{
							Rs485Data[com].Frame.Data[i+2]=*Point.Ram++;
							Rs485Data[com].Frame.Data[i+1]=*Point.Ram++;
							}
						break;
					case FLASH: break;	//for(i=0;i<NofBytes;i++) Rs485Data[com].Frame.Data[i+1]=*Point.Flash++; break;
					case EE: break;	//for(i=0;i<NofBytes;i++) ReadEE(&Rs485Data[com].Frame.Data[i+1],Add*2+i);	break;
					}
				}
			CRC = CRC16(PFrame,Rs485Data[com].NofTx-2);
			Rs485Data[com].Frame.Data[Rs485Data[com].NofTx-4]=lobyte(CRC);
			Rs485Data[com].Frame.Data[Rs485Data[com].NofTx-3]=hibyte(CRC);
			}
		Point.Ram=(char*)&Device.BIOC36.Error[com];
		}
	else
		{
		NofTotalReg = 0x34;
		Device.IOBASE.Error[com].Param=0;
		Add=(Rs485Data[com].Frame.Data[0]<<8)|Rs485Data[com].Frame.Data[1];
		NofReg=(Rs485Data[com].Frame.Data[2]<<8)|Rs485Data[com].Frame.Data[3];
		NofBytes=NofReg*2;
		if(Add>=FLASHBASE)
			{
			if(NofReg>32) Device.IOBASE.Error[com].Param=1;
			else CRC=FLASH;
			}
		else if(Add>=EEBASEADD)
			{
			if(NofReg>32) Device.IOBASE.Error[com].Param=1;
			else CRC=EE;
			}
		else if((Add>=NofTotalReg)||(NofReg>(NofTotalReg-Add))) Device.IOBASE.Error[com].Param=1;
		if(Device.IOBASE.Error[com].Param==0)
			{
			switch(CRC)
				{
				case RAM: Point.Ram=(char*)&Device+Add*2; break;
				case FLASH: Point.Flash=FLASHBASEADD+Add-FLASHBASE; break;
				case EE: Add-=EEBASEADD;
				}
			//NofTxExec[com]=0;
			if(Rs485Data[com].Frame.Comm==WRITECOMM)
				{
				Rs485Data[com].NofTx = 8;
				if(NofBytes!=(Rs485Data[com].Frame.Data[4])) Device.IOBASE.Error[com].Param=1;
				else
					{
					//if(com) Tx485Enable2;		//Disabilita rx 485 e abilita tx (anticipata per fronte cambio dir)
					//else Tx485Enable;

					if(com==REMOTE_COM)
						{
						switch(CRC)
							{
							case RAM: break;
							case FLASH: break;
							case EE: break;
							}
						}
					else
						{
						switch(CRC)
							{
							case RAM: 
								for(i=0;i<NofBytes;i+=2)
									{
									*Point.Ram++=Rs485Data[com].Frame.Data[5+i+1];
									*Point.Ram++=Rs485Data[com].Frame.Data[5+i];
									}
								break;
							case FLASH: break;	//WritePage(Point.Flash,(unsigned short*)&Frame.Data[5]); break;
							case EE: break;
							//for(i=0;i<NofBytes;i++) WriteEE(&Rs485Data[com].Frame.Data[5+i],Add*2+i); 
							//	if(Add<HLEV_EEBASEADD) Flow[SLAVE_COM].Reload=1;
							//	break;
							}
						}
					}
				}
			if(Rs485Data[com].Frame.Comm==READCOMM)
				{
				//if(com) Tx485Enable2;		//Disabilita rx 485 e abilita tx (anticipata per fronte cambio dir)
				//else Tx485Enable;
				Rs485Data[com].NofTx = NofBytes+5;
				Rs485Data[com].Frame.Data[0] = NofBytes;
				switch(CRC)
					{
					case RAM:
						for(i=0;i<NofBytes;i+=2)
							{
							Rs485Data[com].Frame.Data[i+2]=*Point.Ram++;
							Rs485Data[com].Frame.Data[i+1]=*Point.Ram++;
							}
						break;
					case FLASH: break;	//for(i=0;i<NofBytes;i++) Rs485Data[com].Frame.Data[i+1]=*Point.Flash++; break;
					case EE: break;	//for(i=0;i<NofBytes;i++) ReadEE(&Rs485Data[com].Frame.Data[i+1],Add*2+i);	break;
					}
				}
			CRC = CRC16(PFrame,Rs485Data[com].NofTx-2);
			Rs485Data[com].Frame.Data[Rs485Data[com].NofTx-4]=lobyte(CRC);
			Rs485Data[com].Frame.Data[Rs485Data[com].NofTx-3]=hibyte(CRC);
			}
		Point.Ram=(char*)&Device.IOBASE.Error[com];
		}	
	
}

void ToDevice(char ModBusAdd, char Comm, _mqx_uint MemAdd, _mqx_uint NofReg)
{
char* PFrame=(char*)&Rs485Data[MASTER_COM].Frame;
_mqx_uint CRC;
char NofBytes;

	//Tx485Enable2;				//Disabilita rx 485 e abilita tx (anticipata per fronte cambio dir)
	Rs485Data[MASTER_COM].Frame.Add = ModBusAdd;
	Rs485Data[MASTER_COM].Frame.Comm = Comm;
	Rs485Data[MASTER_COM].Frame.Data[0] = hibyte(MemAdd);
	Rs485Data[MASTER_COM].Frame.Data[1] = lobyte(MemAdd);
	Rs485Data[MASTER_COM].Frame.Data[2] = hibyte(NofReg);
	Rs485Data[MASTER_COM].Frame.Data[3] = lobyte(NofReg);
	NofBytes=NofReg*2;
	if(Comm==WRITECOMM) Rs485Data[MASTER_COM].Frame.Data[4] = NofBytes;
	//NofTxExec[MASTER_COM] = 0;
	Rs485Data[MASTER_COM].NofTx = (Comm==WRITECOMM)?NofBytes+9:8;
	CRC = CRC16(PFrame,Rs485Data[MASTER_COM].NofTx-2);
	Rs485Data[MASTER_COM].Frame.Data[Rs485Data[MASTER_COM].NofTx-4] = lobyte(CRC);
	Rs485Data[MASTER_COM].Frame.Data[Rs485Data[MASTER_COM].NofTx-3] = hibyte(CRC);
	//UDRE1IntEnable;				//Abilita UDRE interrupt
}
