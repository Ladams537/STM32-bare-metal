#include "uart.h"

#define GPIOAEN				(1U<<0)
#define UART2EN				(1U<<17)

#define CR1_TE				(1U<<3)
#define CR1_RE				(1U<<2)

#define CR1_UE				(1U<<13)
#define CR1_TXEIE			(1U<<7)
#define CR1_RXNEIE			(1U<<5)

#define DMA1EN				(1U<<21)
#define CHSEL4				(1U<<27)
#define DMA_MEM_INC			(1U<<10)
#define DMA_DIR_MEM_TO_PERIPH	(1U<<6)
#define DMA_CR_TCIE			(1U<<4)
#define DMA_CR_EN			(1U<<0)
#define UART_CR3_DMAT		(1U<<7)

#define SYS_FREQ			16000000
#define APB1_CLK			SYS_FREQ

#define UART_BAUDRATE		115200


static void uart_set_baudrate(USART_TypeDef *USARTx, uint32_t PeriphClk, uint32_t BaudRate);
static uint16_t compute_uart_bd(uint32_t PeriphClk, uint32_t BaudRate);
void uart2_write(int ch);


int __io_putchar(int ch) {
	uart2_write(ch);
	return ch;
}

void dma1_stream6_init(uint32_t src, uint32_t dst, uint32_t len) {
	// enable clock access to DMA
	RCC->AHB1ENR |= DMA1EN;

	// disable DMA1 stream 6
	DMA1_Stream6->CR &= ~DMA_CR_EN;

	// wait until DMA1 stream 6 is disabled
	while (DMA1_Stream6->CR & DMA_CR_EN){}

	// clear all interrupt flags of stream 6
	DMA1->HIFCR |= (1U<<16);
	DMA1->HIFCR |= (1U<<17);
	DMA1->HIFCR |= (1U<<18);
	DMA1->HIFCR |= (1U<<19);
	DMA1->HIFCR |= (1U<<20);
	DMA1->HIFCR |= (1U<<21);

	// set destination buffer
	DMA1_Stream6->PAR = dst;

	// set source buffer
	DMA1_Stream6->M0AR = src;

	// set length
	DMA1_Stream6->NDTR = len;

	// select STREAM6 CH4
	DMA1_Stream6->CR = CHSEL4;

	// enable memory increment
	DMA1_Stream6->CR |= DMA_MEM_INC;

	// configure transfer direction
	DMA1_Stream6->CR |= DMA_DIR_MEM_TO_PERIPH;

	// enable DMA transfer complete interrupt
	DMA1_Stream6->CR |= DMA_CR_TCIE;

	// enable direct mode and disable FIFO
	DMA1_Stream6->FCR = 0;

	// enable DMA1 Stream6
	DMA1_Stream6->CR |= DMA_CR_EN;

	// enable UART2 transmitter DMA
	USART2->CR3 |= UART_CR3_DMAT;

	// enable DMA interrupt in NVIC
	NVIC_EnableIRQ(DMA1_Stream6_IRQn);
}

static void uart_set_baudrate(USART_TypeDef *USARTx, uint32_t PeriphClk, uint32_t BaudRate) {
	USARTx->BRR = compute_uart_bd(PeriphClk, BaudRate);
}

static uint16_t compute_uart_bd(uint32_t PeriphClk, uint32_t BaudRate) {
	return ((PeriphClk + (BaudRate/2U))/BaudRate);
}

void uart2_rxtx_interrupt_init(void) {
	/*
	 * Configure UART GPIO pin
	 * Enable clock access to GPIOA
	 * Set PA2 mode to alternate function mode
	 * Set PA2 alternate function type to UART_TX (AF07)
	 */
	RCC->AHB1ENR |= GPIOAEN;

	GPIOA->MODER &= ~(1U<<4);
	GPIOA->MODER |= (1U<<5);

	GPIOA->AFR[0] |= (1U<<8);
	GPIOA->AFR[0] |= (1U<<9);
	GPIOA->AFR[0] |= (1U<<10);
	GPIOA->AFR[0] &= ~(1U<<11);

	// set PA3 RX
	GPIOA->MODER &= ~(1U<<6);
	GPIOA->MODER |= (1U<<7);

	GPIOA->AFR[0] |= (1U<<12);
	GPIOA->AFR[0] |= (1U<<13);
	GPIOA->AFR[0] |= (1U<<14);
	GPIOA->AFR[0] &= ~(1U<<15);

	/*
	 * Configure UART module
	 * Enable clock access to UART2
	 * Configure the baudrate
	 * Configure the transfer direction
	 * Enable UART module
	 */
	RCC->APB1ENR |= UART2EN;

	uart_set_baudrate(USART2, APB1_CLK, UART_BAUDRATE);

	USART2->CR1 = (CR1_TE | CR1_RE);

	USART2->CR1 |= (CR1_TXEIE | CR1_RXNEIE);

	NVIC_EnableIRQ(USART2_IRQn);

	USART2->CR1 |= CR1_UE;
}

void uart2_rxtx_init(void) {
	/*
	 * Configure UART GPIO pin
	 * Enable clock access to GPIOA
	 * Set PA2 mode to alternate function mode
	 * Set PA2 alternate function type to UART_TX (AF07)
	 */
	RCC->AHB1ENR |= GPIOAEN;

	GPIOA->MODER &= ~(1U<<4);
	GPIOA->MODER |= (1U<<5);

	GPIOA->AFR[0] |= (1U<<8);
	GPIOA->AFR[0] |= (1U<<9);
	GPIOA->AFR[0] |= (1U<<10);
	GPIOA->AFR[0] &= ~(1U<<11);

	// set PA3 RX
	GPIOA->MODER &= ~(1U<<6);
	GPIOA->MODER |= (1U<<7);

	GPIOA->AFR[0] |= (1U<<12);
	GPIOA->AFR[0] |= (1U<<13);
	GPIOA->AFR[0] |= (1U<<14);
	GPIOA->AFR[0] &= ~(1U<<15);

	/*
	 * Configure UART module
	 * Enable clock access to UART2
	 * Configure the baudrate
	 * Configure the transfer direction
	 * Enable UART module
	 */
	RCC->APB1ENR |= UART2EN;

	uart_set_baudrate(USART2, APB1_CLK, UART_BAUDRATE);

	USART2->CR1 = (CR1_TE | CR1_RE);

	USART2->CR1 |= CR1_UE;
}

char uart2_read(void) {
	// make sure receive register is not empty
	while (!(USART2->SR & SR_RXNE)) {}

	// read data
	return USART2->DR;
}

void uart2_write(int ch) {
	// make sure transmit data register is empty
	while (!(USART2->SR & SR_TXE)) {}
	// write to it
	USART2->DR = (ch & 0xFF);
}
