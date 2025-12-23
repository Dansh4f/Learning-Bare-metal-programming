#include "stm32f4xx.h"
#include<stdint.h>
#include <stdio.h>
#include "UART.h"

#define GPIOAENB		(1U<<0)
#define GPIOA_5			(1U<<5)
#define LED				GPIOA_5

char var;

int main(void){

	/*1. Enable  the clock for GPIOA*/
	RCC->AHB1ENR |= GPIOAENB;

	/*2. SET PA5 AS OUTPUT PIN*/
	GPIOA->MODER |= (1U<<10);
	GPIOA->MODER &=~(1U<<11);

	uart2_Rxtx_init();

	while(1)
	{
		var= uart2_Read();
		if(var == '1'){
			GPIOA -> ODR |=LED;
		}
		else if(var == '2'){
			GPIOA -> ODR &=~LED;
		}
		else if(var == '3'){
			for(int i=0; i <= 30;i++){
				GPIOA -> ODR |=LED;
				for(int i =0;i<100000; i++);
				GPIOA -> ODR &=~LED;
				for(int i =0;i<100000; i++);
			}

		}

	}



}

