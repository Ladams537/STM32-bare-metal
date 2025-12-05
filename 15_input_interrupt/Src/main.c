#include <stdio.h>
#include <stdint.h>
#include "stm32f446xx.h"
#include <stdio.h>
#include "uart.h"
#include "adc.h"
#include "systick.h"
#include "tim.h"
#include "exti.h"


#define GPIOAEN			(1U<<0)
#define PIN5			(1U<<5)

#define LED				PIN5


static void exti_callback(void);

int main(void) {
	RCC->AHB1ENR |= GPIOAEN;

	GPIOA->MODER |= (1U<<10);
	GPIOA->MODER &= ~(1U<<11);

	pc13_exti_init();
	uart2_rxtx_init();


	while(1) {}
}

static void exti_callback(void) {
	printf("BTN Pressed... \n\r");
	GPIOA->ODR ^= LED;
}
/*
 * name must be this because this is
 * how it is defined in the vector table
 */
void EXTI15_10_IRQHandler(void) {
	if ((EXTI->PR & LINE13) != 0) {
		EXTI->PR |= LINE13;
		exti_callback();
	}
}


