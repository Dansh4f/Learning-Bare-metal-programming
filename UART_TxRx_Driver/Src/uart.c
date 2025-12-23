#include "UART.h"
#include <stdio.h>



#define GPIOAENB			(1U<<0)
#define UART2EN				(1U<<17)

#define SYS_FREQ			16000000U
#define APB1_CLK			SYS_FREQ

#define UART_BAUDRATE		115200U

#define CR1_TE              (1U<<3)
#define CR1_RE				(1U<<2)
#define CR1_UE				(1U<<13)
#define SR_TXE				(1U<<7)
#define SR_RXNE				(1U<<5)

static uint32_t Cal_uart_div(uint32_t pheriphCLK, uint32_t BaudRate);
static void uart_BaudRate_setup(USART_TypeDef *USARTx, uint32_t pheriphCLK, uint32_t BaudRate);

void uart2_write(int ch);

int __io_putchar(int ch){
	uart2_write(ch);
	return ch;
}

void uart2_Rxtx_init(void){
	/***********Setup uart gpio pin***********/

	/*enable clock to GPIOA*/
	RCC->AHB1ENR |= GPIOAENB;

	/*set PA2 to alternate function mode*/
	GPIOA->MODER &=~(1U<<4);
	GPIOA->MODER |=(1U<<5);

	/*Set alternate function type to UART_TX (AF07)*/
	GPIOA->AFR[0] |= (1U<<8);
	GPIOA->AFR[0] |= (1U<<9);
	GPIOA->AFR[0] |= (1U<<10);
	GPIOA->AFR[0] &=~(1U<<11);

	/*set PA3 to alternate function mode*/
	GPIOA->MODER &=~(1U<<6);
	GPIOA->MODER |= (1U<<7);

	/*Set PA3 alternate function type to UART_RX (AF07)*/
	GPIOA->AFR[0] |=(1U<<12);
	GPIOA->AFR[0] |=(1U<<13);
	GPIOA->AFR[0] |=(1U<<14);
	GPIOA->AFR[0] &=~(1U<<15);

	/***********Setup uart module************/

	/*enable clock access to UART2*/
	RCC->APB1ENR |= UART2EN;

	/*setup BaudRate*/
	uart_BaudRate_setup(USART2, APB1_CLK, UART_BAUDRATE);

	/*Setup The Transfer Direction*/
    USART2->CR1 = (CR1_TE | CR1_RE);

	/*Enable the UART Module*/
    USART2->CR1 |= CR1_UE;
}

void uart2_tx_init(void){
	/***********setup uart gpio pin***********/

	/*enable clock to GPIOA*/
	RCC->AHB1ENR |= GPIOAENB;

	/*set PA2 to alternate function mode*/
	GPIOA->MODER &=~(1U<<4);
	GPIOA->MODER |=(1U<<5);

	/*Set alternate function type to UART_TX (AF07)*/
	GPIOA->AFR[0] |= (1U<<8);
	GPIOA->AFR[0] |= (1U<<9);
	GPIOA->AFR[0] |= (1U<<10);
	GPIOA->AFR[0] &=~(1U<<11);

	/***********setup uart module************/

	/*enable clock access to UART2*/
	RCC->APB1ENR |= UART2EN;

	/*Setup BaudRate*/
	uart_BaudRate_setup(USART2, APB1_CLK, UART_BAUDRATE);

	/*setup The Transfer Direction*/
    USART2->CR1 = CR1_TE;

	/*Enable the UART Module*/
    USART2->CR1 |= CR1_UE;
}

char uart2_Read(void){

	/*Check and make sure the receiver register is not empty for the UART Rx operation */
	while(!(USART2->SR & SR_RXNE)){

	}

	/*Read the data received in Rx pin*/
	return USART2->DR;

}

void uart2_write(int ch){
	/*Check and make sure the transmit register is empty for the UART Tx operation*/
	while(!(USART2->SR & SR_TXE)){

	}
	/*Write to transmit data register*/
	USART2->DR = (ch & 0xff);
}

static void uart_BaudRate_setup(USART_TypeDef *USARTx, uint32_t pheriphCLK, uint32_t BaudRate){
	USARTx->BRR = Cal_uart_div(pheriphCLK, BaudRate);
}

static uint32_t Cal_uart_div(uint32_t pheriphCLK, uint32_t BaudRate){
	return ((pheriphCLK + (BaudRate/2U))/BaudRate);
}
