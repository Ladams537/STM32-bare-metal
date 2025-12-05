#include "stm32f446xx.h"


#define SYSTICK_LOAD_VAL 		16000
#define CTRL_ENABLE				(1U<<0)
#define CTRL_CLKSRC				(1U<<2)
#define CTRL_COUNTFLAG			(1U<<16)
#define CTRL_TICKINT			(1U<<1)

#define ONE_SEC_LOAD			16000000


void systickDelayMs(int delay) {
	// Reload with number of clocks per millisecond
	SysTick->LOAD = SYSTICK_LOAD_VAL;

	// Clear SysTick current value register
	SysTick->VAL = 0;

	// Enable SysTick and select internal clk src
	SysTick->CTRL = CTRL_ENABLE | CTRL_CLKSRC;

	for (int i=0; i<delay; i++) {
		while ((SysTick->CTRL & CTRL_COUNTFLAG) == 0){}
	}
	SysTick->CTRL = 0;

}

void systick_1hz_interrupt(void) {
	SysTick->LOAD = ONE_SEC_LOAD;

	SysTick->VAL = 0;

	SysTick->CTRL = CTRL_ENABLE | CTRL_CLKSRC;

	SysTick->CTRL |= CTRL_TICKINT;
}
