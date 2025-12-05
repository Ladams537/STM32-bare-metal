#include "stm32f446xx.h"
#include <stdio.h>
#include "uart.h"

int main(void) {
	uar2_tx_init();

	while(1) {
		printf("Hello from STM32F4....\n\r");
	}
}





