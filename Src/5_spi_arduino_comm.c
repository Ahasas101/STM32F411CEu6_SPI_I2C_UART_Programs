/*
 * 4_spi_arduino_comm.c
 *HERE THE TRANSIMISSION IS DONE BETWEEN STM32 AND ARDUINO THE ARDUINO ACTS AS A SLAVE AND STM32 AS MASTER ALSO THE
 *TRANSMISSION ONLY STARTS WHEN THE BUTTON IS PRESSED ON THE STM32 BOARD
 *  Created on: Jun 28, 2025
 *      Author: user
 */
#include "stm32f411xx.h"
#include "stm32f411xx_gpio_driver.h"
#include "stm32f411xx_spi_driver.h"
#include <string.h>

void delay(void)
{
	for(uint32_t i = 0 ; i < 500000/2; i++);
}


void SPI2_GPIOInits(void)
{

	GPIO_Handle_t SPIPins;

	SPIPins.pGPIOx = GPIOB;
	SPIPins.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_ALTFN;
	SPIPins.GPIO_PinConfig.GPIO_PinAltFunMode = 5;
	SPIPins.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PP;
	SPIPins.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;
	SPIPins.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;

	//SCLK
	SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_13;
	GPIO_Init(&SPIPins);

	//MOSI
	SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_14;
	GPIO_Init(&SPIPins);

	//SCLK
	SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_15;
	GPIO_Init(&SPIPins);

	//NSS
	SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_12;
	GPIO_Init(&SPIPins);

}

void SPI2_Inits(void)
{
	SPI_Handle_t  SPItest;

		SPItest.pSPIx = SPI2;
		SPItest.SPIConfig.SPI_DeviceMode = SPI_DEVICE_MODE_MASTER;
		SPItest.SPIConfig.SPI_SclkSpeed = SPI_SCLK_SPEED_DIV8;// sclk of 2mhz
		SPItest.SPIConfig.SPI_BusConfig = SPI_BUS_CONFIG_FD;
		SPItest.SPIConfig.SPI_DFF = SPI_DFF_8BITS;
		SPItest.SPIConfig.SPI_CPOL = SPI_CPOL_LOW;
		SPItest.SPIConfig.SPI_CPHA = SPI_CPHA_LOW;
		SPItest.SPIConfig.SPI_SSM = SPI_SSM_DI;// hardware slave management

		SPI_Init(&SPItest);
}

void GPIO_ButtonInit(void)
{
	GPIO_Handle_t Gpiobutton;

	Gpiobutton.pGPIOx = GPIOA;
	Gpiobutton.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_0;
	Gpiobutton.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_IN;
	Gpiobutton.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;
	Gpiobutton.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_PU;

	GPIO_Init(&Gpiobutton);

}

int main(void)
{
	char user_data[] = "Hello world";

	SPI2_GPIOInits();

	SPI2_Inits();

	GPIO_ButtonInit();

	//This bit ( ssoe ) is used when using NSS it must be set in order to use the NSS
	SPI_SSOEConfig(SPI2, ENABLE);
	while(1)
	{
		while( GPIO_ReadFromInputPin(GPIOA, GPIO_PIN_NO_0) );

		delay();

		SPI_PerirpheralControl(SPI2, ENABLE);

		//first send length information
		uint8_t dataLen = strlen(user_data);
		SPI_SendData(SPI2, &dataLen, 1);
		// data to send
		SPI_SendData(SPI2,(uint8_t*)user_data,strlen(user_data));
		// lets confirm Spi is not busy
		while(SPI_GetFlagStatus(SPI2, SPI_BSY_FLAG));
		SPI_PeriClockControl(SPI2, DISABLE);
	}


return 0;
}
