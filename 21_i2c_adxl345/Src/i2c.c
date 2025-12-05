#include "stm32f446xx.h"


#define GPIOBEN			(1U<<1)
#define I2C1EN			(1U<<21)
#define CR1_PE 			(1U<<0)

#define I2C_100KHZ				80
#define SD_MODE_MAX_RISE_TIME	17

#define SR2_BUSY		(1U<<1)
#define CR1_START		(1U<<8)
#define SR1_SB			(1U<<0)
#define SR1_ADDR		(1U<<1)
#define SR1_TXE			(1U<<7)
#define CR1_ACK			(1U<<10)
#define CR1_STOP		(1U<<9)
#define SR1_RXNE		(1U<<6)
#define SR1_BTF			(1U<<2)

/*
 * PB8 ------ SCL
 * PB9 ------ SDA
 */
void I2C1_init(void) {
	// enable clock access for GPIOB
	RCC->AHB1ENR |= GPIOBEN;

	// set PB8 and PB9 to alternate function
	GPIOB->MODER &= ~(1U<<16);
	GPIOB->MODER |= (1U<<17);

	GPIOB->MODER &= ~(1U<<18);
	GPIOB->MODER |= (1U<<19);

	// set PB8 and PB9 output type to open drain
	GPIOB->OTYPER |= (1U<<8);
	GPIOB->OTYPER |= (1U<<9);

	// enable pullup for PB8 and PB9
	GPIOB->PUPDR |= (1U<<16);
	GPIOB->PUPDR &= ~(1U<<17);

	GPIOB->PUPDR |= (1U<<18);
	GPIOB->PUPDR &= ~(1U<<19);

	// set alternate function type to I2C (AF4)
	GPIOB->AFR[1] &= ~(1U<<0);
	GPIOB->AFR[1] &= ~(1U<<1);
	GPIOB->AFR[1] |= (1U<<2);
	GPIOB->AFR[1] &= ~(1U<<3);

	GPIOB->AFR[1] &= ~(1U<<4);
	GPIOB->AFR[1] &= ~(1U<<5);
	GPIOB->AFR[1] |= (1U<<6);
	GPIOB->AFR[1] &= ~(1U<<7);

	// enable clock access to I2C1
	RCC->APB1ENR |= I2C1EN;

	// enter reset mode
	I2C1->CR1 &= ~(1U<<15);

	// set peripheral clock frequency
	I2C1->CR2 = (1U<<4); // 16MHz

	// set I2C to standard mode (100KHz)
	I2C1->CCR = I2C_100KHZ;

	// set I2C rise time
	I2C1->TRISE = SD_MODE_MAX_RISE_TIME;

	// enable I2C1 module
	I2C1->CR1 |= CR1_PE;
}

// slave addr, master addr, pointer to the data we want to write to
void I2C1_byteRead(char saddr, char maddr, char* data) {
	volatile int tmp;

	// wait until bus is NOT busy
	while (I2C1->SR2 & SR2_BUSY){}

	// generate start condition
	I2C1->CR1 |= CR1_START;

	// wait until flag is set
	while (!(I2C1->SR1 & SR1_SB)){}

	// transmit slave address + write
	I2C1->DR = saddr << 1;

	// wait until addr flag is set
	while(!(I2C1->SR1 & SR1_ADDR)){}

	// clear address flag
	tmp = I2C1->SR2;

	// send memory address
	I2C1->DR = maddr;

	// wait until transmitter is empty
	while(!(I2C1->SR1 & SR1_TXE)){}

	// generate re-start condition
	I2C1->CR1 |= CR1_START;

	// wait until flag is set -> a lot of waiting
	while (!(I2C1->SR1 & SR1_SB)){}

	I2C1->DR = saddr << 1 | 1;

	// wait until addr flag is set
	while(!(I2C1->SR1 & SR1_ADDR)){}

	// disable acknowledge
	I2C1->CR1 &= ~CR1_ACK;

	// clear address flag
	tmp = I2C1->SR2;

	// generate stop after data received
	I2C1->CR1 |= CR1_STOP;

	// wait until RXNE flag is set
	while (!(I2C1->SR1 & SR1_RXNE)){}

	// read data from DR and store it
	*data++ = I2C1->DR;
}

void I2C1_burstRead(char saddr, char maddr, int n, char* data) {
	volatile int tmp;

	while (I2C1->SR2 & SR2_BUSY){}
	I2C1->CR1 |= CR1_START;
	while (!(I2C1->SR1 & SR1_SB)){}
	I2C1->DR = saddr << 1;
	while(!(I2C1->SR1 & SR1_ADDR)){}
	tmp = I2C1->SR2;
	while(!(I2C1->SR1 & SR1_TXE)){}
	I2C1->DR = maddr;
	while(!(I2C1->SR1 & SR1_TXE)){}
	I2C1->CR1 |= CR1_START;
	while (!(I2C1->SR1 & SR1_SB)){}
	I2C1->DR = saddr << 1 | 1;
	while(!(I2C1->SR1 & SR1_ADDR)){}
	tmp = I2C1->SR2;
	I2C1->CR1 |= CR1_ACK;
	while (n>0U) {
		// if one byte left
		if (n==1U) {
			I2C1->CR1 &= ~CR1_ACK;
			I2C1->CR1 |= CR1_STOP;
			while (!(I2C1->SR1 & SR1_RXNE)){}
			*data++ = I2C1->DR;
			break;
		} else {
			while (!(I2C1->SR1 & SR1_RXNE)){}
			*data++ = I2C1->DR;
			n--;
		}
	}
}

void I2C1_burstWrite(char saddr, char maddr, int n, char* data) {
	volatile int tmp;

	while (I2C1->SR2 & SR2_BUSY){}
	I2C1->CR1 |= CR1_START;
	while (!(I2C1->SR1 & SR1_SB)){}
	I2C1->DR = saddr << 1;
	while(!(I2C1->SR1 & SR1_ADDR)){}
	tmp = I2C1->SR2;
	while(!(I2C1->SR1 & SR1_TXE)){}
	I2C1->DR = maddr;

	for (int i=0; i<n; i++) {
		// wait until data register is empty
		while(!(I2C1->SR1 & SR1_TXE)){}

		// transmit memory address
		I2C1->DR = *data++;
	}
	while(!(I2C1->SR1 & SR1_BTF)){}
	I2C1->CR1 |= CR1_STOP;
}

