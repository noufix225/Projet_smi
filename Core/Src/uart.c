#include "uart.h"

#define REG(a) (*(volatile uint32_t *)(a))

#define RCC_AHB1ENR REG(0x40023830)
#define RCC_APB1ENR REG(0x40023840)
#define GPIOC_MODER REG(0x40020800)
#define GPIOC_AFRH  REG(0x40020824)
#define GPIOD_MODER REG(0x40020C00)
#define GPIOD_AFRL  REG(0x40020C20)
#define U5_SR  REG(0x40005000)
#define U5_DR  REG(0x40005004)
#define U5_BRR REG(0x40005008)
#define U5_CR1 REG(0x4000500C)
#define NVIC_ISER1 REG(0xE000E104)

#define FIFO_SIZE 256u
static volatile uint8_t FIFO[FIFO_SIZE];
static volatile uint8_t head = 0, tail = 0;

void UART5_Init(void) {

    RCC_AHB1ENR |= (1u << 2) | (1u << 3);
    RCC_APB1ENR |= (1u << 20);

    GPIOC_MODER = (GPIOC_MODER & ~(3u << 24)) | (2u << 24);
    GPIOC_AFRH  = (GPIOC_AFRH  & ~(0xFu << 16)) | (8u << 16);
    GPIOD_MODER = (GPIOD_MODER & ~(3u << 4))  | (2u << 4);
    GPIOD_AFRL  = (GPIOD_AFRL  & ~(0xFu << 8))  | (8u << 8);

    U5_BRR = 0x9C;
    U5_CR1 = 0x342C;
    NVIC_ISER1 |= (1u << (53 - 32));

}


void UART5_Tx(uint8_t byte) {
	// TXE = 1 (bit 7 de SR) si DR est prêt à être écrit
	while (!(U5_SR & (1u << 7)));
	// si DR libre, on transmet byte dans DR register
	U5_DR = byte;

}

uint8_t UART5_Rx(uint8_t *byte){
	if (head == tail) return 0;
	*byte = FIFO[tail];
	tail = (tail + 1) % FIFO_SIZE;
	return 1;
}

void UART5_IRQHandler(void){
	// RXNE = 1 (bit 5 de SR) si DR est prêt à être lu
	if (U5_SR & (1u << 5)) {
		uint8_t b = (uint8_t)U5_DR;
		uint8_t next = (head + 1) % FIFO_SIZE;

		if (next != tail) {
			FIFO[head] = b;
			head = next;
		}

	}
}
