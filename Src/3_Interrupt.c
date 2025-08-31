/*
 * 3_Interrupt.c
 *
 *  Created on: Jun 24, 2025
 *      Author: user
 */
#include "stm32f411xx.h"
#include "stm32f411xx_gpio_driver.h"
#include <string.h>


#define LOW 0
#define BTN_PRESSED LOW

void delay(void)
{
	for(uint32_t i = 0 ; i < 500000/2; i++);
}

int main(void)
{
	GPIO_PeriClockControl(GPIOC, ENABLE);
	GPIO_PeriClockControl(GPIOA, ENABLE);

    GPIO_Handle_t GpioLed;
    GPIO_Handle_t Gpiobutton;

    memset(&GpioLed,0,sizeof(GpioLed));
    memset(&Gpiobutton,0,sizeof(Gpiobutton));

    GpioLed.pGPIOx = GPIOC;
    GpioLed.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_13;
    GpioLed.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_OUT;
    GpioLed.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;
    GpioLed.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PP;
    GpioLed.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;

    GPIO_Init(&GpioLed);



    Gpiobutton.pGPIOx = GPIOA;
    Gpiobutton.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_0;
    Gpiobutton.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_IT_FT;
    Gpiobutton.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;
    Gpiobutton.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_PU;

    GPIO_Init(&Gpiobutton);
    GPIO_IRQPriorityConfig(IRQ_NO_EXTI0, NVIC_IRQ_PRI15);
    GPIO_IRQInterruptConfig(IRQ_NO_EXTI0, ENABLE);
    while(1);
}
void EXTI0_IRQHandler(void)
   {
   	GPIO_IRQHandling(GPIO_PIN_NO_0);
   	GPIO_ToggleOutputPin(GPIOC,GPIO_PIN_NO_13);
   }


