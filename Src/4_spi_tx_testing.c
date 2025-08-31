/*
 * 4_spi_tx_testing.c
 *
 *  Created on: Jun 27, 2025
 *      Author: user
 */
#include "stm32f411xx.h"
#include "stm32f411xx_gpio_driver.h"
#include "stm32f411xx_spi_driver.h"
#include <string.h>
/*
 *  PB-15 -> SPI2 MOSI
 *  PB-14 -> SPI2 MISO
 *  PB-13 -> SPI2 SCLK
 *  FOR AF05
 */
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
}

void SPI2_Inits(void)
{
	SPI_Handle_t  SPItest;

		SPItest.pSPIx = SPI2;
		SPItest.SPIConfig.SPI_DeviceMode = SPI_DEVICE_MODE_MASTER;
		SPItest.SPIConfig.SPI_SclkSpeed = SPI_SCLK_SPEED_DIV2;
		SPItest.SPIConfig.SPI_BusConfig = SPI_BUS_CONFIG_FD;
		SPItest.SPIConfig.SPI_DFF = SPI_DFF_8BITS;
		SPItest.SPIConfig.SPI_CPOL = SPI_CPOL_LOW;
		SPItest.SPIConfig.SPI_CPHA = SPI_CPHA_LOW;
		SPItest.SPIConfig.SPI_SSM = SPI_SSM_EN;

		SPI_Init(&SPItest);
}

int main(void)
{
	char user_data[] = "Hello world";

	SPI2_GPIOInits();

	SPI2_Inits();

	SPI_SSIConfig(SPI2, ENABLE);

	SPI_PerirpheralControl(SPI2, ENABLE);



	SPI_SendData(SPI2,(uint8_t*)user_data,strlen(user_data));

	// lets confirm Spi is not busy
	while(SPI_GetFlagStatus(SPI2, SPI_BUSYFLAG));

	SPI_PeriClockControl(SPI2, DISABLE);

	while(1);

return 0;
}
