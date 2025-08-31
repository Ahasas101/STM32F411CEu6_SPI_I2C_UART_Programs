/*
 * stm32f411xx_rcc_driver.h
 *
 *  Created on: Jul 9, 2025
 *      Author: user
 */

#ifndef INC_STM32F411XX_RCC_DRIVER_H_
#define INC_STM32F411XX_RCC_DRIVER_H_
#include "stm32f411xx.h"

uint32_t RCC_GetPLLOutputClock(void);
uint32_t RCC_GetPCLK1Value(void);
uint32_t RCC_GetPCLK2Value(void);




#endif /* INC_STM32F411XX_RCC_DRIVER_H_ */
