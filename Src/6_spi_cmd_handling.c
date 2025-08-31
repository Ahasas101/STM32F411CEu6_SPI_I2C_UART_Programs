/*
 * 6_spi_cmd_handling.c
 *
 *  Created on: Jun 28, 2025
 *      Author: user
 */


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

//command codes
#define COMMAND_LED_CTRL		0x50
#define COMMAND_SENSOR_READ		0x51
#define COMMAND_LED_READ		0x52
#define COMMAND_PRINT			0x53
#define COMMAND_ID_READ			0x54

#define LED_ON		1
#define LED_OFF		0

//arduino analog pins
#define ANALOG_PIN0		0
#define ANALOG_PIN1		1
#define ANALOG_PIN2		2
#define ANALOG_PIN3		3
#define ANALOG_PIN4		4

// arduino led
#define LED_PIN		9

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

uint8_t SPI_VerifyResponse(uint8_t ackbyte)
{
	if(ackbyte == 0xF5)
	{
		return 1;
	}

	return 0;
}

int main(void)
{
	uint8_t dummy_write = 0xff;
	uint8_t dummy_read;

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

		//1. CMD_LED_CTRL  <PIN NO(1)> 			<VALUE(1)>
		uint8_t commndcode = COMMAND_LED_CTRL;
		uint8_t ackbyte;
		uint8_t args[2];

		// send command
		SPI_SendData(SPI2, &commndcode, 1);

		// do dummy read to clear off the RXNE
		SPI_ReceiveData(SPI2, &dummy_read, 1);

		//send some dummy bits(1 byte) to fetch the response from the slave
		SPI_SendData(SPI2, &dummy_write, 1);

		//read the ack byte received
		SPI_ReceiveData(SPI2, &ackbyte, 1);

		if(SPI_VerifyResponse(ackbyte))
		{

			args[0] = LED_PIN;
			args[1] = LED_ON;

			//send arguments
			SPI_SendData(SPI2, (uint8_t*)args, 2);

		}

//2. CMD_SENSOR_READ 		<analog_pin_number(1)>
		while( GPIO_ReadFromInputPin(GPIOA, GPIO_PIN_NO_0) );
		delay();

		commndcode = COMMAND_LED_READ;
		// send command
		SPI_SendData(SPI2, &commndcode, 1);

		// do dummy read to clear off the RXNE
		SPI_ReceiveData(SPI2, &dummy_read, 1);

		//send some dummy bits(1 byte) to fetch the response from the slave
		SPI_SendData(SPI2, &dummy_write, 1);

		//read the ack byte received
		SPI_ReceiveData(SPI2, &ackbyte, 1);
		if(SPI_VerifyResponse(ackbyte))
		{
		args[0] = ANALOG_PIN0;
		//send arguments
		SPI_SendData(SPI2, (uint8_t*)args, 2);
		// do dummy read to clear off the RXNE
		SPI_ReceiveData(SPI2, &dummy_read, 1);

		//insert some delay so that slave can ready with the data
		delay();

		//send some dummy bits(1 byte) to fetch the response from the slave
		SPI_SendData(SPI2, &dummy_write, 1);

		//read the actual read
		uint8_t analog_read;
		SPI_ReceiveData(SPI2, &analog_read, 1);

		}

//3. COMMAND_LED_READ		<pin no>
		while(GPIO_ReadFromInputPin(GPIOA, GPIO_PIN_NO_0))
			delay();
		commndcode = COMMAND_SENSOR_READ;
		// send command
		SPI_SendData(SPI2, &commndcode, 1);

		// do dummy read to clear off the RXNE
		SPI_ReceiveData(SPI2, &dummy_read, 1);

		//send some dummy bits(1 byte) to fetch the response from the slave
		SPI_SendData(SPI2, &dummy_write, 1);

		//read the ack byte received
		SPI_ReceiveData(SPI2, &ackbyte, 1);
		if(SPI_VerifyResponse(ackbyte))
				{
				args[0] = LED_PIN;
				//send arguments
				SPI_SendData(SPI2, (uint8_t*)args, 2);
				// do dummy read to clear off the RXNE
				SPI_ReceiveData(SPI2, &dummy_read, 1);

				//insert some delay so that slave can ready with the data
				delay();

				//send some dummy bits(1 byte) to fetch the response from the slave
				SPI_SendData(SPI2, &dummy_write, 1);

				//read the actual read
				uint8_t analog_read;
				SPI_ReceiveData(SPI2, &analog_read, 1);

				}
//4.COMMAND_PRINT	<len> 		<message>
		while( GPIO_ReadFromInputPin(GPIOA, GPIO_PIN_NO_0) );

		delay();

		SPI_PerirpheralControl(SPI2, ENABLE);


		commndcode = COMMAND_PRINT;

		char data[] = "Hello Ahasas";


		// send command
		SPI_SendData(SPI2, &commndcode, 1);

		// do dummy read to clear off the RXNE
		SPI_ReceiveData(SPI2, &dummy_read, 1);

		//send some dummy bits(1 byte) to fetch the response from the slave
		SPI_SendData(SPI2, &dummy_write, 1);

		//read the ack byte received
		SPI_ReceiveData(SPI2, &ackbyte, 1);

		if(SPI_VerifyResponse(ackbyte))
		{
			//send arguments
			SPI_SendData(SPI2, (uint8_t*)strlen(data), 1);
			//send message
			SPI_SendData(SPI2, (uint8_t*)data, strlen(data));

		}

// 5. COMMAND_ID_READ
		uint8_t arr[10];
		uint8_t i;
		while(GPIO_ReadFromInputPin(GPIOA, GPIO_PIN_NO_0))
		delay();
		commndcode = COMMAND_ID_READ;
		// send command
		SPI_SendData(SPI2, &commndcode, 1);

		// do dummy read to clear off the RXNE
		SPI_ReceiveData(SPI2, &dummy_read, 1);

		//send some dummy bits(1 byte) to fetch the response from the slave
		SPI_SendData(SPI2, &dummy_write, 1);

		//read the ack byte received
		SPI_ReceiveData(SPI2, &ackbyte, 1);
		if(SPI_VerifyResponse(ackbyte))
			{
				for(i=0; i<10; i++)
				{
					//send dummy byte to fetch data from slave
					SPI_SendData(SPI2, &dummy_write,1);
					SPI_ReceiveData(SPI2, arr, 1);
				}

			}



		while(SPI_GetFlagStatus(SPI2, SPI_BSY_FLAG));
		SPI_PeriClockControl(SPI2, DISABLE);
	}


return 0;
}
