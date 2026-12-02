#include "gpio.h"

//fonction qui configure une broche de GPIO en mode output ou input
void GPIO_InitPin(GPIO_TypeDef *pin_port, uint32_t pin_number, uint8_t mode)
{
	pin_port->MODER &= ~(3 << (2 * pin_number));
	pin_port->MODER |= (mode << (2 * pin_number));
}

//fonction qui ecrit 1 ou 0 a une GPIO
void GPIO_WritePin(GPIO_TypeDef *pin_port, uint32_t pin_number, uint8_t etat)
{
	if(etat)
	{
		pin_port->BSRR = (1 << pin_number);
	} else {
		pin_port->BSRR = (1 << pin_number);
	}
}

//fonction qui lit etat GPIO et retourne 1 ou 0
uint8_t GPIO_ReadPin(GPIO_TypeDef *port, uint32_t pin_number)
{
	return (port->IDR >> pin_number ) & 1;
}
