#include "spi.h"

#include "spi.h"
#define REG(a) (*(volatile uint32_t *)(a))
#define RCC_AHB1ENR REG(0x40023830)
#define RCC_APB2ENR REG(0x40023844)
#define GPIOF_MODER REG(0x40021400)
#define GPIOF_AFRL  REG(0x40021420)
#define GPIOF_AFRH  REG(0x40021424)
#define SPI5_CR1 REG(0x40015000)
#define SPI5_SR  REG(0x40015008)
#define SPI5_DR  REG(0x4001500C)

void SPI_Initialisation(void)
{
    RCC_AHB1ENR |= (1u << 5);
    RCC_APB2ENR |= (1u << 20);

    // PF7, PF8, PF9 -> AF mode
    GPIOF_MODER &= ~((3u << 14) | (3u << 16) | (3u << 18));
    GPIOF_MODER |=  ((2u << 14) | (2u << 16) | (2u << 18));
    // AF5: PF7 in AFRL (bits 28-31), PF8/PF9 in AFRH (bits 0-7)
    GPIOF_AFRL = (GPIOF_AFRL & ~(0xFu << 28)) | (5u << 28);
    GPIOF_AFRH = (GPIOF_AFRH & ~0xFFu) | 0x55u;

    SPI5_CR1 = 0xC304;
    SPI5_CR1 |= (1u << 6);
}

void SPI_Transmit(uint8_t *data, uint32_t len)
{
    for (uint32_t i = 0; i < len; i++) {
        while (!(SPI5_SR & (1u << 1)));   // TXE
        SPI5_DR = data[i];
    }
    while (!(SPI5_SR & (1u << 1)));       // last byte in shift register
    while (SPI5_SR & (1u << 7));          // BSY
}

