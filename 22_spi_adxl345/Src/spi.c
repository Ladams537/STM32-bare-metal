#include "spi.h"


#define SPI1EN			(1U<<12)
#define GPIOAEN			(1U<<0)

#define SR_TXE			(1U<<1)
#define SR_RXNE			(1U<<0)
#define SR_BSY			(1U<<7)

/*
 * PA5 -> CLK
 * PA6 -> MISO
 * PA7 -> MOSI
 * PA9 -> Slave Select
 */
void spi_gpio_init(void) {
	// enable clock access to GPIOA
	RCC->AHB1ENR |= GPIOAEN;

	// set PA5, PA6, PA7 to alternate function mode
	// PA5
	GPIOA->MODER &= ~(1U<<10);
	GPIOA->MODER |= (1U<<11);

	// PA6
	GPIOA->MODER &= ~(1U<<12);
	GPIOA->MODER |= (1U<<13);

	// PA7
	GPIOA->MODER &= ~(1U<<14);
	GPIOA->MODER |= (1U<<15);

	// Set PA9 as output pin
	GPIOA->MODER |= (1U<<18);
	GPIOA->MODER &= ~(1U<<19);

	// Set PA5, PA6, PA7 alternate function type to SPI1
	GPIOA->AFR[0] |= (1U<<20);
	GPIOA->AFR[0] &= ~(1U<<21);
	GPIOA->AFR[0] |= (1U<<22);
	GPIOA->AFR[0] &= ~(1U<<23);

	GPIOA->AFR[0] |= (1U<<24);
	GPIOA->AFR[0] &= ~(1U<<25);
	GPIOA->AFR[0] |= (1U<<26);
	GPIOA->AFR[0] &= ~(1U<<27);

	GPIOA->AFR[0] |= (1U<<28);
	GPIOA->AFR[0] &= ~(1U<<29);
	GPIOA->AFR[0] |= (1U<<30);
	GPIOA->AFR[0] &= ~(1U<<31);
}

void spi1_config(void) {
	// enable clock access to SPI1
	RCC->AHB2ENR |= SPI1EN;

	// set clock to fPCLK/4
	SPI1->CR1 |= (1U<<3);
	SPI1->CR1 &= ~(1U<<4);
	SPI1->CR1 &= ~(1U<<5);

	// set CPOL to 1 and CPHA to 1
	SPI1->CR1 |= (1U<<0);
	SPI1->CR1 |= (1U<<1);

	// enable full duplex
	SPI1->CR1 &= ~(1U<<10);

	// set MSB first
	SPI1->CR1 &= ~(1U<<7);

	// set mode to master
	SPI1->CR1 |= (1U<<2);

	// set 8-bit data mode
	SPI1->CR1 &= ~(1U<11);

	// select software slave management
	// by setting SSM = 1 and SSI = 1
	SPI1->CR1 |= (1U<<8);
	SPI1->CR1 |= (1U<<9);

	// enable SPI register
	SPI1->CR1 |= (1U<<6);
}

void spi1_transmit(uint8_t *data, uint32_t size) {
	uint32_t i = 0;
	uint8_t temp;

	while (i < size) {
		// wait until TXE is set
		while(!(SPI1->SR & SR_TXE)){}

		// write data to data register
		SPI1->DR = data[i];
		i++;
	}
	// wait until TXE is set
	while(!(SPI1->SR & SR_TXE)){}

	// wait for BUSY FLAG to reset
	while(SPI1->SR & SR_BSY){}

	// clear OVR flag
	// clearing is weird -> read on SPI_DR register
	// followed by read access to the SPI_SR register
	temp = SPI1->DR;
	temp = SPI1->SR;
}

void spi1_receive(uint8_t *data, uint32_t size) {
	while (size) {
		// send dummy data
		SPI1->DR = 0;

		// waiting for RXNE flag to be set
		while(!(SPI1->SR & SR_RXNE)){}

		// read data from data register
		*data++ = SPI1->DR;
		size--;
	}
}

// pull low to enable
void cs_enable(void) {
	GPIOA->ODR &= ~(1U<<9);
}

// pull high to disable
void cs_disable(void) {
	GPIOA->ODR |= (1U<<9);
}
