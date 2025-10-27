
#ifndef __RC522__
#define __RC522__

#include "main.h"

typedef enum {
    MI_OK,
    MI_NOTAGERR,
    MI_ERR
} RC522_Status;

void RC522_Init(void);
void RC522_Reset(void);
void RC522_AntennaOn(void);
void RC522_AntennaOff(void);
void RC522_WriteReg(uint8_t addr, uint8_t val);
uint8_t RC522_ReadReg(uint8_t addr);
RC522_Status RC522_Request(uint8_t reqMode, uint8_t *tagType);
RC522_Status RC522_Anticoll(uint8_t *serNum);
void RC522_Halt(void);
void RC522_CalculateCRC(uint8_t *inData, uint8_t len, uint8_t *outData);


#endif
