#ifndef SPI_H
#define SPI_H

#include <stdint.h>
#include "stm32f4xx.h"

void SPI_Initialisation(void);
void SPI_Transmit(uint8_t * data, uint32_t length);

#endif
