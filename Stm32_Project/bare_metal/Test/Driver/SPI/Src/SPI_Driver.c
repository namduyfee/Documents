
#include "SPI_Driver.h"


void config_SPI1(void)
{

    RCC->APB2ENR |= RCC_APB2ENR_SPI1EN;   // Enable SPI1
    // === Cấu hình SPI1 ====
    SPI1->CR1 = 0;
    SPI1->CR1 |= SPI_CR1_MSTR;        // Master mode
    SPI1->CR1 |= SPI_CR1_BR_1;        // Baudrate = fPCLK / 8
    SPI1->CR1 |= SPI_CR1_SSI | SPI_CR1_SSM; // Software NSS = 1 (avoid mode fault)
    SPI1->CR1 &= ~SPI_CR1_CPOL;       // Clock polarity = 0
    SPI1->CR1 &= ~SPI_CR1_CPHA;       // Clock phase = 0
    SPI1->CR1 &= ~SPI_CR1_DFF;        // 8-bit data frame
    SPI1->CR1 &= ~SPI_CR1_LSBFIRST;   // MSB first

    SPI1->CR1 |= SPI_CR1_SPE;         // Enable SPI

}

void transmit_SPI(uint8_t data)
{
    // Đợi cho đến khi TXE (Transmit buffer empty) được set
    while (!(SPI1->SR & SPI_SR_TXE));

    // Ghi dữ liệu vào SPI data register
    SPI1->DR = data;

    // Đợi cho đến khi BSY (Busy flag) được clear (đảm bảo gửi xong)
    while (SPI1->SR & SPI_SR_BSY);
}

uint8_t receive_SPI(void)
{
    // Đợi TXE sẵn sàng
    while (!(SPI1->SR & SPI_SR_TXE));

    // Gửi dummy byte để tạo xung clock
    SPI1->DR = 0xFF;

    // Đợi nhận xong (RXNE = 1)
    while (!(SPI1->SR & SPI_SR_RXNE));

    // Đọc dữ liệu nhận được
    return SPI1->DR;
}
