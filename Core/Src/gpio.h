
#ifndef GPIO_H
#define GPIO_H

#include "stm32f4xx.h"
#include <stdint.h>

//fonction qui configure une broche de GPIO en mode output ou input
void GPIO_InitPin(GPIO_TypeDef *pin_port, uint32_t pin_number, uint8_t mode);

//fonction qui ecrit 1 ou 0 a une GPIO
void GPIO_WritePin(GPIO_TypeDef *pin_port, uint32_t pin_number, uint8_t etat);

//fonction qui lit etat GPIO et retourne 1 ou 0
uint8_t GPIO_ReadPin(GPIO_TypeDef *pin_port, uint32_t pin_number);


#endif


