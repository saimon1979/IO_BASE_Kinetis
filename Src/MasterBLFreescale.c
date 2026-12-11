
#include "MFS_USB.h"
#include "Def.h"

#include <string.h>
#include <lwmsgq.h>

#include <hostapi.h>
#include <mqx_host.h>
#include <host_dev_list.h>
#include <usb_host_msd_bo.h>
#include <usb_host_hub_sm.h>

#include "usb_task.h"
#include "usb_file.h"
#include "crc.h"
#include "IOExpL.h"

void InitRead(void)
{
	IOEXPL_Databuf[0] = 0;
	IOEXPL_Databuf[1] = 0;
	IOEXPL_Databuf[2] = 0;
	Rs485Data[SLAVE_COM].P_Buf485 = IOEXPL_Databuf;
	gVar.CommTimer = gVar.Timer5ms;
}

void ReadCom(void)
{
_mqx_uint bytes=0,i;

	bytes = read( Rs485, Rs485Data[SLAVE_COM].Buf485, 1 );
	for(i=0;i<bytes;i++)
		{
		*Rs485Data[SLAVE_COM].P_Buf485 = Rs485Data[SLAVE_COM].Buf485[i];
		if((Rs485Data[SLAVE_COM].P_Buf485 - IOEXPL_Databuf) < DATABUF_SIZE)
			Rs485Data[SLAVE_COM].P_Buf485++;
		}
}

_mqx_uint ReadBytes(_mqx_uint n, _mqx_uint timeout)
{
	ReadCom();
	if((gVar.Timer5ms - gVar.CommTimer) < timeout)
		{
		if((Rs485Data[SLAVE_COM].P_Buf485 - IOEXPL_Databuf) < n) return READ_BUSY;
		InitRead();
		return READ_OK;
		}
	InitRead();
	return READ_TIMEOUT;
}

void WriteBytes(_mqx_uint num)
{
_mqx_uint i,n;

    for(i=0;i<num;)
    	{
    	WDogHandler();
    	if((num - i) < BSPCFG_SCI0_QUEUE_SIZE) n = num-i;
    	else n = BSPCFG_SCI0_QUEUE_SIZE;
    	i += write(Rs485, &IOEXPL_Databuf[i], n);
    	fflush( Rs485 );
    	ioctl( Rs485, IO_IOCTL_SERIAL_WAIT_FOR_TC, NULL );
    	}
}

void EvaluateCRC(_mqx_uint n)
{
_mqx_uint i;

	CRC_Reset(0xffff);
    for(i=0;i<n;i++) CRC_AddByte(IOEXPL_Databuf[i]);
}

_mqx_uint CheckAck(_mqx_uint crc)
{
	_mqx_uint r;
	r = ReadBytes((crc?3:1),CRC_READ_TIMEOUT);
	if(r == READ_OK)
		{
		if(IOEXPL_Databuf[0] == BOOT_CMD_ACK)
			{
			if(crc)
				{
				EvaluateCRC(1);
				if(IOEXPL_Databuf[1] != CRC_GetResultHigh()) return READ_ERR;
			    if(IOEXPL_Databuf[2] != CRC_GetResultLow()) return READ_ERR;
				}
			IOEXPL_Databuf[0] = 0;
			IOEXPL_Databuf[1] = 0;
			IOEXPL_Databuf[2] = 0;
			return READ_OK;
			}
		}
	return r;
}

void CommandQuit(void)
{
    IOEXPL_Databuf[0] = BOOT_CMD_QUIT;
	EvaluateCRC(1);
    IOEXPL_Databuf[1] = CRC_GetResultHigh();
    IOEXPL_Databuf[2] = CRC_GetResultLow();
    WriteBytes(3);
}

void CommandErase(_mqx_uint Add)
{
	AddressType address;
	
	address.complete = Add;
    IOEXPL_Databuf[0] = BOOT_CMD_ERASE;
    IOEXPL_Databuf[1] = address.Bytes.hh;
    IOEXPL_Databuf[2] = address.Bytes.hl;
    IOEXPL_Databuf[3] = address.Bytes.lh;
    IOEXPL_Databuf[4] = address.Bytes.ll;
	EvaluateCRC(5);
    IOEXPL_Databuf[5] = CRC_GetResultHigh();
    IOEXPL_Databuf[6] = CRC_GetResultLow();
    WriteBytes(7);
	
}

void CommandWrite(_mqx_uint Add)
{
	AddressType address;
	
	address.complete = Add;
    IOEXPL_Databuf[0] = BOOT_CMD_WRITE;
    IOEXPL_Databuf[1] = address.Bytes.hh;
    IOEXPL_Databuf[2] = address.Bytes.hl;
    IOEXPL_Databuf[3] = address.Bytes.lh;
    IOEXPL_Databuf[4] = address.Bytes.ll;
    IOEXPL_Databuf[5] = FLASH_WRITE_PAGE;
	EvaluateCRC(6+FLASH_WRITE_PAGE);
    IOEXPL_Databuf[6+FLASH_WRITE_PAGE] = CRC_GetResultHigh();
    IOEXPL_Databuf[7+FLASH_WRITE_PAGE] = CRC_GetResultLow();
    WriteBytes(8+FLASH_WRITE_PAGE);
}


void CommandWriteNack(void)
{
    IOEXPL_Databuf[0] = BOOT_CMD_NACK;
    WriteBytes(1);
}
#if 1
_mqx_int IO_Exp_Loader(void)
{
	IOEXPL_Status = IOEXPL_WAIT_ACK;
	PowerOn_CRC;
	IOEXPL_Databuf = (char*)_mem_alloc_zero(DATABUF_SIZE);
	if(IOEXPL_Databuf == NULL) return 1;
	InitRead();
	while(1)
	{
	WDogHandler();
	switch(IOEXPL_Status)
		{
		case IOEXPL_WAIT_ACK:
			switch(CheckAck(0))
				{
				case READ_BUSY: break;
				case READ_ERR: break;
				default:
					CommandWriteNack();
					InitRead();
					IOEXPL_Status = IOEXPL_FLUSH_READ;
				}
			break;
		case IOEXPL_FLUSH_READ:
			switch(CheckAck(0))
				{
				case READ_BUSY: break;
				case READ_OK:
					IOEXPL_Status = IOEXPL_WAIT_ACK;
					break;
				default:
					Mem_Index = RELOCATED_VECTORS;
					IOEXPL_Status = IOEXPL_ERASE_MEM;
				}
			break;
		case IOEXPL_ERASE_MEM:
			CommandErase(Mem_Index);
			InitRead();
			IOEXPL_Status = IOEXPL_ERASE_MEM_CHECK;
		case IOEXPL_ERASE_MEM_CHECK:
			switch(CheckAck(1))
				{
				case READ_BUSY: break;
				case READ_OK:
					Mem_Index += FLASH_ERASE_PAGE;
					if(Mem_Index >= K10_256_MEM_SIZE)
						{
						Mem_Index = K10_256_MEM_SIZE-FLASH_WRITE_PAGE;
						if(ReadBlock((uint8_t*)DATABUF_START,10,0)) IOEXPL_Status = IOEXPL_BOOT_ERR;
						else IOEXPL_Status = IOEXPL_WRITE;
						}
					else IOEXPL_Status = IOEXPL_ERASE_MEM;
					break;
				default: IOEXPL_Status = IOEXPL_BOOT_ERR;
				}
			break;
		case IOEXPL_WRITE: case IOEXPL_LAST_WRITE:
			CommandWrite(Mem_Index);
			InitRead();
			IOEXPL_Status++;
			break;
		case IOEXPL_WRITE_CHECK:
			switch(CheckAck(1))
				{
				case READ_BUSY: break;
				case READ_OK:
					if(Mem_Index == K10_256_MEM_SIZE-FLASH_WRITE_PAGE)
						Mem_Index = RELOCATED_VECTORS;
					else Mem_Index += FLASH_WRITE_PAGE;
					if(Mem_Index >= K10_256_MEM_SIZE) IOEXPL_Status = IOEXPL_BOOT_END;
					switch(ReadBlock((uint8_t*)DATABUF_START,FLASH_WRITE_PAGE,0))
					{
					case READ_BLOK_OK:
						IOEXPL_Status = IOEXPL_WRITE;
						break;
					case READ_BLOK_END_OF_FILE:
						IOEXPL_Status = IOEXPL_LAST_WRITE;
						break;
					case READ_BLOK_ERR:
						IOEXPL_Status = IOEXPL_BOOT_ERR;
						break;
					}
					break;
				default: IOEXPL_Status = IOEXPL_BOOT_ERR;
				}
			break;
		case IOEXPL_LAST_WRITE_CHECK:
			switch(CheckAck(1))
				{
				case READ_BUSY: break;
				case READ_OK:
					CommandQuit();
					InitRead();
					IOEXPL_Status = IOEXPL_QUIT_CHECK;
					break;
				default: IOEXPL_Status = IOEXPL_BOOT_ERR;
				}
			break;
		case IOEXPL_QUIT_CHECK:
			switch(CheckAck(0))
				{
				case READ_BUSY: break;
				case READ_OK:
					gVar.CommTimer = gVar.Timer5ms;
					IOEXPL_Status = IOEXPL_BOOT_END;
					break;
				default: IOEXPL_Status = IOEXPL_BOOT_ERR;
				}
			break;
		case IOEXPL_BOOT_END:
			if((gVar.Timer5ms - gVar.CommTimer) < COMM_TIMEOUT) break;
			return 0;
		case IOEXPL_BOOT_ERR:
			return 1;
		}
	}
}

#else
uint16 crc;
#define CRC_CCITT16_SEED 0xFFFF

void CRC_AddByte1(uint8 data);

void CRC_AddByte1(uint8 data)
{
  unsigned int x;

  crc ^= data << 8;                               /* XOR hi-byte of CRC w/dat    */
  for (x = 8; x; --x)                             /* Then, for 8 bit shifts...   */
        if (crc & 0x8000)                        /* Test hi order bit of CRC    */
               crc = crc << 1 ^ 0x1021;          /* if set, shift & XOR w/$1021 */
        else
               crc <<= 1;                        /* Else, just shift left once. */
}

extern _mqx_uint CRC16(char* Pntr, _mqx_uint Num);


void IO_Exp_Loader(void)
{
	uint16 i;
	unsigned long* p;
	PowerOn_CRC;
	//CRC_Init();
	CRC_GPOLY = 0x8005;
	IOEXPL_Databuf = (char*)_mem_alloc_zero(DATABUF_SIZE);
	for(i=0;i<12;i++) IOEXPL_Databuf[i]=i;
	crc = CRC_CCITT16_SEED;
	for(i=0;i<12;i++) CRC_AddByte1(IOEXPL_Databuf[i]);
	EvaluateCRC(12);
	EvaluateCRC(12);
	EvaluateCRC(12);
	CRC_Reset(0xffff);
	CRC_CRCLL = 0x01;
	CRC_Reset(0xffff);
	CRC_CRCLL = 0x01;
	CRC_Reset(0xffff);
	CRC_CRCLL = 0x01;
	CRC_Reset(0xffff);
	CRC_CRCLL = 0x01;
	CRC_Reset(0xffff);
	CRC_CRCL = 0x01;
	CRC_Reset(0xffff);
	CRC_CRC = 0x01;
    crc = CRC_GetResult();
	//for(i=0;i<12;i++) *p++=i;
	crc = CRC16(IOEXPL_Databuf,12);
}

#endif
