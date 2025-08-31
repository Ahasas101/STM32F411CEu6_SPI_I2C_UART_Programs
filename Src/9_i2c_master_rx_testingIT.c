/*
 * 9_i2c_master_rx_testingIT.c
 *
 *  Created on: Jul 4, 2025
 *      Author: user
 */

#include "stm32f411xx.h"
#include <stdio.h>

//flag variable
uint8_t rxComplt = RESET;

#define MY_ADDR 0x61
#define SLAVE_ADDR 0x68

#define READ_LEN_COMMAND	0x51
#define READ_DATA_COMMAND	0X52


I2C_Handle_t I2C1Handle;

uint8_t rcvbuffer[32];

void delay(void)
{
	for(uint32_t i = 0 ; i < 500000/2; i++);
}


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

	GPIO_ButtonInit();

	I2C1_Inits();

	// I2C IRQ CONFIGURATIONS
	I2C_IRQInterruptConfig(IRQ_NO_I2C1_EV, ENABLE);
	I2C_IRQInterruptConfig(IRQ_NO_I2C1_ER, ENABLE);

	I2C_PerirpheralControl(I2C1, ENABLE);

	// ack bit is made 1 after PE = 1
	I2C1Handle.pI2Cx->CR1 |= (1 << I2C_CR1_ACK);

	while(1)
	{
	// wait for button pressed
	while( GPIO_ReadFromInputPin(GPIOA, GPIO_PIN_NO_0) );
	delay();

	// To send the first command to receive the len info
	uint8_t temp = READ_LEN_COMMAND;

	while(I2C_MasterSendDataIT(&I2C1Handle, &temp, 1, SLAVE_ADDR, I2C_ENABLE_SR) != I2C_READY);

	uint8_t len;

	// Master receiving the len
	while(I2C_MasterReceiveDataIT(&I2C1Handle, &len, 1, SLAVE_ADDR,I2C_ENABLE_SR) != I2C_READY);

	rxComplt = RESET;

	//To send the command to read the data
	temp = READ_DATA_COMMAND;

	while(I2C_MasterSendDataIT(&I2C1Handle, &temp, 1, SLAVE_ADDR, I2C_ENABLE_SR) != I2C_READY);


	// Master receiving the data
	while(I2C_MasterReceiveDataIT(&I2C1Handle, rcvbuffer, len, SLAVE_ADDR,I2C_DISABLE_SR) != I2C_READY);

	rxComplt = RESET;

	//wait till rx completes
	while(rxComplt != SET);

	rcvbuffer[len+1] = '\0';

	printf("Data : %s", rcvbuffer);

	rxComplt = RESET;
	}

}

void I2C1_EV_IRQHandler(void)
{
	I2C_EV_IRQHandling(&I2C1Handle);

}

void I2C1_ER_IRQHandler(void)
{
	I2C_ER_IRQHandling(&I2C1Handle);
}

void I2C_ApplicationEventCallback(I2C_Handle_t *pI2CHandle, uint8_t AppEv)
{
	if( AppEv == I2C_EV_TX_CMPLT)
	{
		printf("Tx is completed\n");
	}
	else if( AppEv == I2C_EV_RX_CMPLT)
	{
		printf("Rx is completed\n");

		rxComplt = SET;
	}
	else if( AppEv == I2C_EV_STOP)
	{
		printf("STOP condition detected\n");

	}
	else if( AppEv == I2C_ERROR_AF)
	{
		printf("ERROR: ACK failure\n");
		// In master mode, happens when slave fails to ACK the byte sent

		I2C_CloseSendData(&I2C1Handle);
		// generate the stop condition to release the bus
		I2C_GenerateStopCondition(I2C1);
		// hang in infinite loop
		while(1);

	}

	else if( AppEv == I2C_ERROR_BERR)
	{
		printf("ERROR: Bus error\n");
		// Bus error occurs when misplaced start or stop condition happens
	}
	else if( AppEv == I2C_ERROR_ARLO)
	{
		printf("ERROR: Arbitration lost\n");
		// Arbitration lost in multi-master scenario
	}

	else if( AppEv == I2C_ERROR_OVR)
	{
		printf("ERROR: Overrun/Underrun\n");
		// Data register was not read/written in time
	}
	else if( AppEv == I2C_ERROR_TIMEOUT)
	{
		printf("ERROR: Timeout detected\n");
		// Timeout in communication
	}


}
