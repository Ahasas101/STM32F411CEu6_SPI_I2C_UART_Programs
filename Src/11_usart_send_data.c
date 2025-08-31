/*
 * usart_send_data.c
 *
 *  Created on: Jul 10, 2025
 *      Author: user
 */
/*
 * Write a program to send some message over sart from stm32 board to arduino borad . the arduino board will display the message ( on arduino serial
 * modinal ) sent from the st board
 * baud rate : 115200bps
 * frame format : 1 stop bits, 8bits, no partiy
 */

#include <string.h>
#include "stm32f411xx.h"

char msg[1024] = "Rudresh Raand...\n\r";

USART_Handle_t usart2_handle;

void delay(void)
{
	for(uint32_t i = 0 ; i < 500000/2; i++);
}

void USART2_Init(void)
{
	usart2_handle.pUSARTx = USART2;
	usart2_handle.USART_Config.USART_Baud = USART_STD_BAUD_115200;
	usart2_handle.USART_Config.USART_HWFlowControl = USART_HW_FLOW_CTRL_NONE;
	usart2_handle.USART_Config.USART_Mode = USART_MODE_ONLY_TX;
	usart2_handle.USART_Config.USART_NoOfStopBits = USART_STOPBITS_1;
	usart2_handle.USART_Config.USART_WordLength = USART_WORDLEN_8BITS;
	usart2_handle.USART_Config.USART_ParityControl = USART_PARITY_DISABLE;
	USART_Init(&usart2_handle);


}

void USART2_GPIOInit()
{
	GPIO_Handle_t usart_gpios;

	usart_gpios.pGPIOx = GPIOA;
	usart_gpios.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_ALTFN;
	usart_gpios.GPIO_PinConfig.GPIO_PinAltFunMode = 7;
	usart_gpios.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PP;
	usart_gpios.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;
	usart_gpios.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_PU;

	usart_gpios.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_2;
	GPIO_Init(&usart_gpios);
	usart_gpios.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_3;
	GPIO_Init(&usart_gpios);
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
	USART2_GPIOInit();

	USART2_Init();

	GPIO_ButtonInit();

	USART_PeripheralControl(USART2, ENABLE);

	while(1)
	{

		while(GPIO_ReadFromInputPin(GPIOA,GPIO_PIN_NO_0));

		delay();


		USART_SendData(&usart2_handle, (uint8_t*)msg, strlen(msg));

	}


	return 0;
}
