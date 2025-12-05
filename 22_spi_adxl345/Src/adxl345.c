#include "adxl345.h"
#include <stdint.h>


#define MULTI_BYTE_EN		0x40
#define	READ_OPERATION		0x80


void adxl_read (uint8_t address, uint8_t * rxdata) {
	address |= READ_OPERATION;
	address |= MULTI_BYTE_EN;
	cs_enable();
	spi1_transmit(&address, 1);
	spi1_receive(rxdata, 6);
	cs_disable();
}

void adxl_write (uint8_t address, char value) {
	uint8_t data[2];

	// enable multi-byte, place address in buffer
	data[0] = address | MULTI_BYTE_EN;

	// place data in buffer
	data[1] = value;

	// pull cs line low to enable slave
	cs_enable();

	// transmit data and address
	spi1_transmit(data, 2);

	// pull cs high to disable slave
	cs_disable();
}

void adxl_read_values (uint8_t reg) {
}

void adxl_init(void) {
	// enable I2C
	spi_gpio_init();
	spi1_config();

	// set data format range to +-4g
	adxl_write(DATA_FORMAT_R, FOUR_G);

	// reset all bits
	adxl_write(POWER_CTRL_R, RESET);

	// configure power control measure bit
	adxl_write(POWER_CTRL_R, SET_MEASURE_B);
}
