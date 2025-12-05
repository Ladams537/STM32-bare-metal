#include <stdio.h>
#include <stdint.h>
#include "stm32f446xx.h"
#include <stdio.h>
#include "uart.h"
#include "adc.h"


uint32_t sensor_value;


static void adc_callback(void);

int main(void) {
	uart2_rxtx_init();
	pa1_adc_interrupt_init();
	start_conversion();

	while(1) {}
}


static void adc_callback(void) {
	sensor_value = (ADC1->DR);
	printf("Sensor value : %d \n\r", (int)sensor_value);
}
void ADC_IRQHandler(void) {
	// check for EOC in SR
	if ((ADC1->SR & SR_EOC) != 0) {
		// clear EOC
		ADC1->SR &= ~SR_EOC;

		adc_callback();
	}
}


