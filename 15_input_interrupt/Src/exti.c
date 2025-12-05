#include "exti.h"


#define GPIOCEN			(1U<<2)
#define SYSCFGEN		(1U<<14)


void pc13_exti_init(void) {
	__disable_irq();

	RCC->AHB1ENR |= GPIOCEN;

	GPIOC->MODER &= ~(1U<<26);
	GPIOC->MODER &= ~(1U<<27);

	RCC->APB2ENR |= SYSCFGEN;

	SYSCFG->EXTICR[2] |= (1U<<5);

	EXTI->IMR |= (1U<<13);

	EXTI->FTSR |= (1U<<13);

	NVIC_EnableIRQ(EXTI15_10_IRQn);

	__enable_irq();
}


