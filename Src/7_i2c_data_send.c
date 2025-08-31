/*
 * 7_i2c_data_send.c
 *
 *  Created on: Jul 1, 2025
 *      Author: user
 */

/*
 * When button on the stm32 board is pressed , master should send data to the arduino board (slave) .
 * The data received by the arduino board will be displayed on the serial monitor terminal of the arduino ide
 * I2C scl = 400kHz( Standard mode)
 * external pull up resistor = 3.3K for sda and scl line
 */
#include "stm32f411xx.h"
#include <string.h>

#define MY_ADDR 0x61
#define SLAVE_ADDR 0x68

void delay(void)
{
	for(uint32_t i = 0 ; i < 500000/2; i++);
}

I2C_Handle_t I2C1Handle;

// some data
uint8_t some_data[] = "We are testing I2C master Tx\n";

void I2C1_GPIO_Init(void)
{
	GPIO_Handle_t I2CPins;
	I2CPins.pGPIOx = GPIOB;
	I2CPins.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_ALTFN;
	I2CPins.GPIO_PinConfig.GPIO_PinAltFunMode = 4;
	I2CPins.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_OD;
	I2CPins.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_PU;
	I2CPins.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;

	// for SCL
	I2CPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_6;
	GPIO_Init(&I2CPins);

	// for SDA
	I2CPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_7;
	GPIO_Init(&I2CPins);

}

void I2C1_Inits(void)
{
	I2C1Handle.pI2Cx = I2C1;
	I2C1Handle.I2C_Config.I2C_ACKControl = I2C_ACK_ENABLE;
	I2C1Handle.I2C_Config.I2C_DeviceAddress = MY_ADDR; // this is not needed here but you can give
	I2C1Handle.I2C_Config.I2C_FMDutyCycle = I2C_FM_DUTY_2; // not using fm you can keep anything here
	I2C1Handle.I2C_Config.I2C_SCLSpeed = I2C_SCL_SPEED_SM;

	I2C_Init(&I2C1Handle);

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
	I2C1_GPIO_Init();

	I2C1_Inits();

	GPIO_ButtonInit();

	// ENABLE  the i2c peripheral
	I2C_PerirpheralControl(I2C1, ENABLE);
	while(1)
	{
	// wait for button pressed
	while( GPIO_ReadFromInputPin(GPIOA, GPIO_PIN_NO_0) );
	delay();

	// send some data
	I2C_MasterSendData(&I2C1Handle, some_data, strlen((char*)some_data), SLAVE_ADDR);
	}

}
