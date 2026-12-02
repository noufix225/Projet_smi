#ifndef UART_H
#define UART_H

#include "stm32f4xx.h"
#include <stdint.h>

// fonction d'initialisation
void UART5_Init(void);
// fonction pour la transmission Tx
void UART5_Tx(uint8_t byte);
// fonction pour la reception Rx
uint8_t UART5_Rx(uint8_t *byte);



#endif
