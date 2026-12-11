/*
 * IOExpL.h
 *
 *  Created on: Jan 13, 2016
 *      Author: CampaniM
 */

#ifndef IOEXPL_H_
#define IOEXPL_H_

/** Bootloader commands */
#define BOOT_CMD_IDENT 'I'
#define BOOT_CMD_WRITE 'W'
#define BOOT_CMD_ERASE 'E'
#define BOOT_CMD_ACK  0xFC
#define BOOT_CMD_NACK 0x03
#define BOOT_CMD_QUIT 'Q'
#define BOOT_CMD_READ 'R'

#define FLASH_WRITE_PAGE 	128
#define FLASH_ERASE_PAGE 	2048
#define RELOCATED_VECTORS	0x2000
#define K10_256_MEM_SIZE	0x40000

#define DATABUF_SIZE 		0x200
#define DATABUF_START		&IOEXPL_Databuf[6]

#define CRC_READ_TIMEOUT	400		//*5ms	2s


typedef union Address 
{
  unsigned long complete;
  struct
  {
    unsigned short low;
    unsigned short high;        
  }Words;
  struct
  {
    unsigned char ll;
    unsigned char lh;
    unsigned char hl;
    unsigned char hh;
  }Bytes;
}AddressType;

enum {IOEXPL_WAIT_ACK=0,IOEXPL_FLUSH_READ,IOEXPL_ERASE_MEM,IOEXPL_ERASE_MEM_CHECK,IOEXPL_WRITE,IOEXPL_WRITE_CHECK,
	IOEXPL_LAST_WRITE,IOEXPL_LAST_WRITE_CHECK,IOEXPL_QUIT_CHECK,IOEXPL_BOOT_END,IOEXPL_BOOT_ERR};

void InitRead(void);
void ReadCom(void);
_mqx_uint ReadBytes(_mqx_uint n, _mqx_uint timeout);
void WriteBytes(_mqx_uint num);
void EvaluateCRC(_mqx_uint n);
_mqx_uint CheckAck(_mqx_uint crc);
void CommandQuit(void);
void CommandErase(_mqx_uint Add);
void CommandWrite(_mqx_uint Add);
void CommandWriteNack(void);
_mqx_int IO_Exp_Loader(void);

extern _mqx_uint WDogHandler(void);
extern uint32_t ReadBlock(uint8_t *buffer,uint32_t size,uint32_t BlockNum);
extern uint_32 T4L_Status;
extern void FileHandler(void);

uint_32 IOEXPL_Status = IOEXPL_WAIT_ACK;
_mqx_uint Mem_Index;
char* IOEXPL_Databuf;

extern pointer Rs485,Rs485_Atmel;
extern rs485data Rs485Data[N_COM];
extern gvar gVar;

enum {READ_BUSY = 0,READ_OK,READ_TIMEOUT,READ_ERR};

#endif /* IOEXPL_H_ */
