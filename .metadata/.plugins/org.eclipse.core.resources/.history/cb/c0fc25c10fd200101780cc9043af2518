#include <stdio.h>
#include <stdint.h>
#include "stm32f446xx.h"
#include <stdio.h>
#include "uart.h"
#include "adxl345.h"


int16_t x, y, z;
float xg, yg, zg;
extern uint8_t data_rec[6];
const float FOUR_G_SCALE_FACT = 0.0078;


int main(void) {
	adxl_init();

	while(1) {
		adxl_read_values(DATA_START_ADDR);

		x = ((data_rec[1]<<8)| data_rec[0]);
		y = ((data_rec[3]<<8)| data_rec[3]);
		z = ((data_rec[5]<<8)| data_rec[4]);

		xg = x * FOUR_G_SCALE_FACT;
		yg = y * FOUR_G_SCALE_FACT;
		zg = z * FOUR_G_SCALE_FACT;
	}
}
