#include <stdio.h>
#include <stdint.h>
#include "stm32f446xx.h"
#include <stdio.h>
#include "uart.h"
#include "adc.h"
#include "systick.h"
#include "tim.h"


int main(void) {
	/*
	 * not accessing output data register of LED
	 * yet it is toggling
	 * called: **output compare**
	 * toggling pin periodically using a timer
	 */
	tim2_pa5_output_compare();

	while(1) {

	}
}





