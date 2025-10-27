
#include "RC522.h"

// ==== GPIO RC522 ====
#define RC522_CS_LOW()     (GPIOA->BSRR = (1 << (4 + 16)))  // PA4 LOW
#define RC522_CS_HIGH()    (GPIOA->BSRR = (1 << 4))         // PA4 HIGH
#define RC522_RST_LOW()    (GPIOA->BSRR = (1 << (3 + 16)))  // PA3 LOW
#define RC522_RST_HIGH()   (GPIOA->BSRR = (1 << 3))         // PA3 HIGH

// ==== Lệnh PCD (MFRC522 Command word) ====
#define PCD_IDLE           0x00
#define PCD_AUTHENT        0x0E
#define PCD_RECEIVE        0x08
#define PCD_TRANSMIT       0x04
#define PCD_TRANSCEIVE     0x0C
#define PCD_RESETPHASE     0x0F
#define PCD_CALCCRC        0x03

// ==== Lệnh PICC (MIFARE Command word) ====
#define PICC_REQIDL        0x26
#define PICC_REQALL        0x52
#define PICC_ANTICOLL      0x93
#define PICC_SELECTTAG     0x93
#define PICC_HALT          0x50

// ==== Thanh ghi ====
#define CommandReg         0x01
#define CommIEnReg         0x02
#define CommIrqReg         0x04
#define ErrorReg           0x06
#define Status1Reg         0x07
#define FIFODataReg        0x09
#define FIFOLevelReg       0x0A
#define ControlReg         0x0C
#define BitFramingReg      0x0D
#define ModeReg            0x11
#define TxControlReg       0x14
#define CRCResultRegL      0x22
#define CRCResultRegM      0x21
#define DivIrqReg 0x05

#define MAX_LEN 16

// ==== Giao tiếp thanh ghi ====
void RC522_WriteReg(uint8_t addr, uint8_t val)
{
    RC522_CS_LOW();
    transmit_SPI((addr << 1) & 0x7E);
    transmit_SPI(val);
    RC522_CS_HIGH();
}

uint8_t RC522_ReadReg(uint8_t addr)
{
    uint8_t val;
    RC522_CS_LOW();
    transmit_SPI(((addr << 1) & 0x7E) | 0x80);
    val = receive_SPI();
    RC522_CS_HIGH();
    return val;
}

// ==== Gửi nhiều byte ====
void RC522_SetBits(uint8_t reg, uint8_t mask)
{
    uint8_t tmp = RC522_ReadReg(reg);
    RC522_WriteReg(reg, tmp | mask);
}

void RC522_ClearBits(uint8_t reg, uint8_t mask)
{
    uint8_t tmp = RC522_ReadReg(reg);
    RC522_WriteReg(reg, tmp & (~mask));
}

// ==== Reset chip ====
void RC522_Reset(void)
{
    RC522_RST_LOW();
    for (volatile int i = 0; i < 10000; i++);
    RC522_RST_HIGH();
    for (volatile int i = 0; i < 10000; i++);
}

// ==== Init RC522 ====
void RC522_Init(void)
{
    RC522_Reset();
    RC522_WriteReg(CommandReg, PCD_RESETPHASE);
    RC522_WriteReg(ModeReg, 0x3D);       // Auto
    RC522_WriteReg(TxControlReg, 0x03);  // Bật anten
}

// ==== Bật antenna ====
void RC522_AntennaOn(void)
{
    if (!(RC522_ReadReg(TxControlReg) & 0x03))
        RC522_WriteReg(TxControlReg, 0x03);
}

void RC522_AntennaOff(void)
{
    RC522_ClearBits(TxControlReg, 0x03);
}

// ==== Gửi lệnh và nhận phản hồi từ thẻ ====
RC522_Status RC522_ToCard(uint8_t command, uint8_t *sendData, uint8_t sendLen,
                          uint8_t *backData, uint8_t *backLen)
{
    RC522_Status status = MI_ERR;
    uint8_t irqEn = 0x00, waitIRq = 0x00;
    uint8_t lastBits, n;
    uint16_t i;

    if (command == PCD_TRANSCEIVE) {
        irqEn = 0x77;
        waitIRq = 0x30;
    }

    RC522_WriteReg(CommIEnReg, irqEn | 0x80);
    RC522_ClearBits(CommIrqReg, 0x80);
    RC522_WriteReg(CommandReg, PCD_IDLE);
    RC522_WriteReg(FIFOLevelReg, 0x80);

    for (i = 0; i < sendLen; i++)
        RC522_WriteReg(FIFODataReg, sendData[i]);

    RC522_WriteReg(CommandReg, command);
    if (command == PCD_TRANSCEIVE)
        RC522_SetBits(BitFramingReg, 0x80);

    i = 2000;
    do {
        n = RC522_ReadReg(CommIrqReg);
        i--;
    } while (i && !(n & 0x01) && !(n & waitIRq));

    RC522_ClearBits(BitFramingReg, 0x80);

    if (i) {
        if (!(RC522_ReadReg(ErrorReg) & 0x1B)) {
            status = MI_OK;
            if (command == PCD_TRANSCEIVE) {
                n = RC522_ReadReg(FIFOLevelReg);
                lastBits = RC522_ReadReg(ControlReg) & 0x07;
                if (lastBits)
                    *backLen = (n - 1) * 8 + lastBits;
                else
                    *backLen = n * 8;

                for (i = 0; i < n; i++)
                    backData[i] = RC522_ReadReg(FIFODataReg);
            }
        }
    }

    return status;
}

// ==== Yêu cầu thẻ (REQA hoặc WUPA) ====
RC522_Status RC522_Request(uint8_t reqMode, uint8_t *tagType)
{
    RC522_Status status;
    uint8_t backBits;

    RC522_WriteReg(BitFramingReg, 0x07);
    tagType[0] = reqMode;

    status = RC522_ToCard(PCD_TRANSCEIVE, tagType, 1, tagType, &backBits);

    if ((status != MI_OK) || (backBits != 0x10))
        status = MI_ERR;

    return status;
}

// ==== Anti-collision ====
RC522_Status RC522_Anticoll(uint8_t *serNum)
{
    RC522_Status status;
    uint8_t i, serNumCheck = 0;
    uint8_t unLen;
    uint8_t buffer[2] = {PICC_ANTICOLL, 0x20};

    RC522_WriteReg(BitFramingReg, 0x00);

    status = RC522_ToCard(PCD_TRANSCEIVE, buffer, 2, serNum, &unLen);
    if (status == MI_OK) {
        for (i = 0; i < 4; i++)
            serNumCheck ^= serNum[i];

        if (serNumCheck != serNum[4])
            status = MI_ERR;
    }

    return status;
}

// ==== Dừng thẻ ====
void RC522_Halt(void)
{
    uint8_t buffer[4];

    buffer[0] = PICC_HALT;
    buffer[1] = 0;
    RC522_CalculateCRC(buffer, 2, &buffer[2]);

    RC522_ToCard(PCD_TRANSCEIVE, buffer, 4, NULL, 0);
}

// ==== Tính CRC ====
void RC522_CalculateCRC(uint8_t *inData, uint8_t len, uint8_t *outData)
{
    uint8_t i;

    RC522_WriteReg(CommandReg, PCD_IDLE);
    RC522_WriteReg(DivIrqReg, 0x04);
    RC522_SetBits(FIFOLevelReg, 0x80);

    for (i = 0; i < len; i++)
        RC522_WriteReg(FIFODataReg, inData[i]);

    RC522_WriteReg(CommandReg, PCD_CALCCRC);

    i = 0xFF;
    while (!(RC522_ReadReg(DivIrqReg) & 0x04) && --i);

    outData[0] = RC522_ReadReg(CRCResultRegL);
    outData[1] = RC522_ReadReg(CRCResultRegM);
}
