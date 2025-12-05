#include <stdio.h>
#include <stdint.h>
#include "stm32f446xx.h"
#include <stdio.h>
#include "uart.h"
#include "adc.h"
#include "systick.h"


#define GPIOAEN			(1U<<0)
#define PIN5			(1U<<5)

#define LED				PIN5


int main(void) {
	// Enable clock access to GPIOA
	RCC->AHB1ENR |= GPIOAEN;

	// Set PIN5 as output ping
	GPIOA->MODER |= (1U<<10);
	GPIOA->MODER &= ~(1U<<11);

	uart2_rxtx_init();

	while(1) {
		printf("A second passed !! \n\r");
		GPIOA->ODR ^= LED;
		systickDelayMs(1000);
	}
}





