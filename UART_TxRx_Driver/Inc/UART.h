/*
 * UART.h
 *
 *  Created on: Dec 13, 2025
 *      Author: dell
 */

#ifndef UART_H_
#define UART_H_

#include <stdint.h>
#include "stm32f4xx.h"


void uart2_tx_init(void);
void uart2_Rxtx_init(void);
char uart2_Read(void);

#endif /* UART_H_ */
