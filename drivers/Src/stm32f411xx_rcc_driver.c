/*
 * stm32f411xx_rcc_driver.c
 *
 *  Created on: Jul 9, 2025
 *      Author: user
 */
#include "stm32f411xx_rcc_driver.h"

uint16_t AHB_PreScalar[8] = {2,4,8,16,64,128,256,512};
uint8_t APB1_PreScalar[4] = {2,4,8,16};
uint8_t APB2_PreScalar[4] = {2,4,8,16};


uint32_t RCC_GetPLLOutputClock(void)
{
	// pll not used in this course
	return 0;
}



uint32_t RCC_GetPCLK1Value(void)
{
	uint32_t pclk1, SystemClk;

	uint8_t clksrc, temp, ahbp, apb1p;

	clksrc = (RCC->CFGR >> 2) & 0x3;

	if(clksrc == 0)
	{
		SystemClk = 16000000;
	}
	else if (clksrc == 1)
	{
		SystemClk = 25000000;
	}
	else if(clksrc == 2)
	{
		// not used in this course
		SystemClk = RCC_GetPLLOutputClock();
	}
	// For AHB
	temp = ((RCC->CFGR >> 4) & 0xF);
	if(temp < 8)
	{
		ahbp = 1;
	}
	else
	{
		ahbp = AHB_PreScalar[temp-8];
	}
	// FOR APB1
	temp = ((RCC->CFGR >> 10));

	if(temp < 4)
	{
		apb1p = 1;
	}
	else
	{
		apb1p = APB1_PreScalar[temp-4];
	}
	pclk1 = (SystemClk/ ahbp)/ apb1p;
	return pclk1;

}

uint32_t RCC_GetPCLK2Value(void)
{
	uint32_t pclk2, SystemClk;

	uint8_t clksrc, temp, ahbp, apb2p;

	clksrc = (RCC->CFGR >> 2) & 0x3;

	if(clksrc == 0)
	{
		SystemClk = 16000000;
	}
	else if (clksrc == 1)
	{
		SystemClk = 25000000;
	}
	else if(clksrc == 2)
	{
		// not used in this course
		SystemClk = RCC_GetPLLOutputClock();
	}
	// For AHB
	temp = ((RCC->CFGR >> 4) & 0xF);
	if(temp < 8)
	{
		ahbp = 1;
	}
	else
	{
		ahbp = AHB_PreScalar[temp-8];
	}
	// FOR APB2
	temp = ((RCC->CFGR >> 13));

	if(temp < 4)
	{
		apb2p = 1;
	}
	else
	{
		apb2p = APB2_PreScalar[temp-4];
	}
	pclk2 = (SystemClk/ ahbp)/ apb2p;
	return pclk2;

}


