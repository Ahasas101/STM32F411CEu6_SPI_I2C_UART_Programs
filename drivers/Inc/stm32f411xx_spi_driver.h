/*
 * stm32f411xx_spi_driver.h
 *
 *  Created on: Jun 26, 2025
 *      Author: user
 */

#ifndef INC_STM32F411XX_SPI_DRIVER_H_
#define INC_STM32F411XX_SPI_DRIVER_H_

#include "stm32f411xx.h"

/*
 * FLAGS IN SR REGISTER
 */
#define SPI_RXNE_FLAG        (1 << SPI_SR_RXNE)  // Receive buffer not empty
#define SPI_TXE_FLAG         (1 << SPI_SR_TXE)  // Transmit buffer empty
#define SPI_CHSIDE_FLAG      (1 << SPI_SR_CHSIDE) // Channel side (used in I2S mode)
#define SPI_UDR_FLAG         (1 << SPI_SR_UDR) // Underrun flag
#define SPI_CRCERR_FLAG      (1 << SPI_SR_CRCERR)  // CRC error flag
#define SPI_MODF_FLAG        (1 << SPI_SR_MODF)  // Mode fault
#define SPI_OVR_FLAG         (1 << SPI_SR_OVR)  // Overrun flag
#define SPI_BSY_FLAG         (1 << SPI_SR_BSY)  // Busy flag
#define SPI_FRE_FLAG         (1 << SPI_SR_FRE)  // TI frame

typedef struct
{
	uint8_t SPI_DeviceMode;
	uint8_t SPI_BusConfig;
	uint8_t SPI_SclkSpeed;
	uint8_t SPI_DFF;
	uint8_t SPI_CPOL;
	uint8_t SPI_CPHA;
	uint8_t SPI_SSM;

}SPI_Config_t;

typedef struct
{
	SPI_RegDef_t	*pSPIx;
	SPI_Config_t	SPIConfig;
	// below members are required for intterupt based API's
	uint8_t 		*pTxBuffer; // To store the app. TX buffer address
	uint8_t 		*pRxBuffer; // To store the app. RX buffer address
	uint32_t 		TxLen; // To store Tx len
	uint32_t 		RxLen; // To store Rx len
	uint8_t 		TxState; // To store Tx state
	uint8_t 		RxState; // To store Rx state

}SPI_Handle_t;


#define SPI_DEVICE_MODE_MASTER		1
#define SPI_DEVICE_MODE_SLAVE		0


#define SPI_BUS_CONFIG_FD					1
#define SPI_BUS_CONFIG_HD					2
#define SPI_BUS_CONFIG_SIMPLEX_RXONLY		3


#define SPI_SCLK_SPEED_DIV2					0
#define SPI_SCLK_SPEED_DIV4					1
#define SPI_SCLK_SPEED_DIV8					2
#define SPI_SCLK_SPEED_DIV16				3
#define SPI_SCLK_SPEED_DIV32				4
#define SPI_SCLK_SPEED_DIV64				5
#define SPI_SCLK_SPEED_DIV128				6
#define SPI_SCLK_SPEED_DIV256				7


#define SPI_CPOL_HIGH		1
#define SPI_CPOL_LOW		0

#define SPI_CPHA_HIGH		1
#define SPI_CPHA_LOW		0


#define SPI_SSM_EN		1
#define SPI_SSM_DI		0

#define SPI_DFF_8BITS				0
#define SPI_DFF_16BITS				1

#define SPI_READY			0
#define SPI_BUSY_IN_RX		1
#define SPI_BUSY_IN_TX		2

//possible spi application events
#define SPI_EVENT_TX_CMPLT		1
#define SPI_EVENT_RX_CMPLT		2
#define SPI_EVENT_OVR_ERR		3
#define SPI_EVENT_CRC_ERR		4
/*
 * *************************API's""""""""""""""""""""""""""""""""""""""""""""
 */

void SPI_PeriClockControl(SPI_RegDef_t *pSPIx, uint8_t EnorDi);

void SPI_Init(SPI_Handle_t *pSPIHandle);
void SPI_DeInit(SPI_RegDef_t *pSPIx);

/*
 * DATA SEND AND RECEIVE
 */

void SPI_SendData(SPI_RegDef_t *pSPIx, uint8_t *pTxBuffer, uint32_t Len);
void SPI_ReceiveData(SPI_RegDef_t *pSPIx, uint8_t *pRxBuffer, uint32_t Len);
// interrupt based api's( non blocking )
uint8_t SPI_SendDataIT(SPI_Handle_t *pSPIHandle, uint8_t *pTxBuffer, uint32_t Len);
void SPI_ReceiveDataIT(SPI_Handle_t *pSPIHandle, uint8_t *pRxBuffer, uint32_t Len);

/*
 * IRQ CONFIGURATION AND ISR HANDLING
 */

void SPI_IRQInterruptConfig(uint8_t IRQNumber, uint8_t EnorDi);
void SPI_IRQPriorityConfig(uint8_t IRQNumber, uint32_t IRQPriority);
void SPI_IRQHandling(SPI_Handle_t *pHandle);

/*
 * OTHER PERIPHERALS API'S
 */

uint8_t SPI_GetFlagStatus(SPI_RegDef_t *pSPIx, uint32_t FlagName);

void SPI_PerirpheralControl(SPI_RegDef_t *pSPIx, uint8_t EnorDi);

// This makes NSS signal internally high and avoid MODF error
void SPI_SSIConfig(SPI_RegDef_t *pSPIx, uint8_t EnorDi);

//This bit ( ssoe ) is used when using NSS it must be set in order to use the NSS
void SPI_SSOEConfig(SPI_RegDef_t *pSPIx, uint8_t EnorDi);

void SPI_ClearOVRFLAG(SPI_RegDef_t *pSPIx);
void SPI_CloseTransmission(SPI_Handle_t *pSPIHandle);
void SPI_CloseReception(SPI_Handle_t *pSPIHandle);

/*
 * Application callback
 */
void SPI_ApplicationEventCallback(SPI_Handle_t *pSPIHandle, uint8_t AppEv);



#endif /* INC_STM32F411XX_SPI_DRIVER_H_ */
