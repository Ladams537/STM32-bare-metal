/*
 * exti.h
 *
 *  Created on: 5 Dec 2025
 *      Author: louisadams
 */

#ifndef EXTI_H_
#define EXTI_H_

#include "stm32f446xx.h"
void pc13_exti_init(void);

#define LINE13		(1U<<13)
#endif /* EXTI_H_ */
