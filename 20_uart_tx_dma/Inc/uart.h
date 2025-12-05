#ifndef UART_H_
#define UART_H_
#include <stdint.h>
#include "stm32f446xx.h"

void uart2_rxtx_init(void);
char uart2_read(void);
void uart2_rxtx_interrupt_init(void);
void dma1_stream6_init(uint32_t src, uint32_t dst, uint32_t len);

#define SR_TXE				(1U<<7)
#define SR_RXNE 			(1U<<5)
#define HISR_TCIF6			(1U<<21)
#define HISFCR_CTCIF6		(1U<<21)

#endif /* UART_H_ */
