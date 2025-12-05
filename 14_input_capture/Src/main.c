#include <stdio.h>
#include <stdint.h>
#include "stm32f446xx.h"
#include <stdio.h>
#include "uart.h"
#include "adc.h"
#include "systick.h"
#include "tim.h"


int timestamp = 0;

/*
 * Set up: Connect a jumper wire from PA5 to PA6
 */
int main(void) {
	/*
	 * not accessing output data register of LED
	 * yet it is toggling
	 * called: **output compare**
	 * toggling pin periodically using a timer
	 */
	tim2_pa5_output_compare();
	tim3_pa6_input_capture();

	while(1) {
		// wait until edge captured
		while (!(TIM3->SR & SR_CC1IF)){}

		// read value
		timestamp = TIM3->CCR1;
	}
}





