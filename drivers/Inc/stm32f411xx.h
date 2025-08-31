

#ifndef INC_STM32F411XX_H_
#define INC_STM32F411XX_H_

#include <stdint.h>
#include <stddef.h>

/********************************PROCESSOR SPECIFIC DETAILS *******************************
 *
 */
#define NO_PR_BITS_IMPLEMENTED			4

#define NVIC_ISER0 			((volatile uint32_t*)0xE000E100)
#define NVIC_ISER1 			((volatile uint32_t*)0xE000E104)
#define NVIC_ISER2 			((volatile uint32_t*)0xE000E108)
#define NVIC_ISER3 			((volatile uint32_t*)0xE000E10C)

#define NVIC_ICER0 			((volatile uint32_t*)0xE000E180)
#define NVIC_ICER1 			((volatile uint32_t*)0xE000E184)
#define NVIC_ICER2 			((volatile uint32_t*)0xE000E188)
#define NVIC_ICER3 			((volatile uint32_t*)0xE000E18C)


#define NVIC_PR_BASE_ADDR 	((volatile uint32_t*)0xE000E400)

/******************************MICROCONTROLLER DETAILS ************************************
 *
 */


/*			MEMORY ADDRESS 			*/
#define FLASH_BASEADDR		0x08000000U
#define SRAM1_BASEADDR		0x20000000U
#define SRAM				SRAM1_BASEADDR
#define ROM_BASEADDR 		0x1FFF0000U


/*			BUS ADDRESS			*/
#define PERIPH_BASEADDR				0x40000000U
#define APB1PERIPH_BASEADDR			PERIPH_BASEADDR
#define APB2PERIPH_BASEADDR			0x40010000U
#define AHB1PERIPH_BASEADDR			0x40020000U
#define AHB2PERIPH_BASEADDR			0x50000000U


/*			PERIPHERAL BASE ADDRESS		*/

/* FOR AHB1 */
#define GPIOA_BASEADDR				(AHB1PERIPH_BASEADDR + 0x0000)
#define GPIOB_BASEADDR				(AHB1PERIPH_BASEADDR + 0x0400)
#define GPIOC_BASEADDR				(AHB1PERIPH_BASEADDR + 0x0800)
#define GPIOD_BASEADDR				(AHB1PERIPH_BASEADDR + 0x0C00)
#define GPIOE_BASEADDR				(AHB1PERIPH_BASEADDR + 0x1000)
#define GPIOH_BASEADDR				(AHB1PERIPH_BASEADDR + 0x1C00)
#define RCC_BASEADDR 				(AHB1PERIPH_BASEADDR + 0x3800)

/* FOR APB1 */
#define SPI2_BASEADDR 				(APB1PERIPH_BASEADDR + 0x3800)
#define SPI3_BASEADDR 				(APB1PERIPH_BASEADDR + 0x3C00)
#define I2C1_BASEADDR 				(APB1PERIPH_BASEADDR + 0x5400)
#define I2C2_BASEADDR 				(APB1PERIPH_BASEADDR + 0x5800)
#define I2C3_BASEADDR 				(APB1PERIPH_BASEADDR + 0x5C00)
#define USART2_BASEADDR 			(APB1PERIPH_BASEADDR + 0x4400)

/* FOR APB2 */
#define USART1_BASEADDR 			(APB2PERIPH_BASEADDR + 0x1000)
#define USART6_BASEADDR 			(APB2PERIPH_BASEADDR + 0x1400)
#define SPI1_BASEADDR 			    (APB2PERIPH_BASEADDR + 0x3000)
#define SPI4_BASEADDR 				(APB2PERIPH_BASEADDR + 0x3400)
#define EXTI_BASEADDR 				(APB2PERIPH_BASEADDR + 0x3C00)
#define SYSCFG_BASEADDR 			(APB2PERIPH_BASEADDR + 0x3800)

/* STRUCTURES */
typedef struct
{
	volatile uint32_t MODER;
	volatile uint32_t OTYPER;
	volatile uint32_t OSPEEDR;
	volatile uint32_t PUPDR;
	volatile uint32_t IDR;
	volatile uint32_t ODR;
	volatile uint32_t BSRR;
	volatile uint32_t LCKR;
	volatile uint32_t AFR[2];
} GPIO_RegDef_t;

typedef struct
{
	volatile uint32_t CR;
	volatile uint32_t PLLCFGR;
	volatile uint32_t CFGR;
	volatile uint32_t CIR;
	volatile uint32_t AHB1RSTR;
	volatile uint32_t AHB2RSTR;
	uint32_t RESERVED1[2];
	volatile uint32_t APB1RSTR;
	volatile uint32_t APB2RSTR;
	uint32_t RESERVED2[2];
	volatile uint32_t AHB1ENR;
	volatile uint32_t AHB2ENR;
	uint32_t RESERVED3[2];
	volatile uint32_t APB1ENR;
	volatile uint32_t APB2ENR;
	uint32_t RESERVED4[2];
	volatile uint32_t AHB1LPENR;
	volatile uint32_t AHB2LPENR;
	uint32_t RESERVED5[2];
	volatile uint32_t APB1LPENR;
	volatile uint32_t APB2LPENR;
	uint32_t RESERVED6[2];
	volatile uint32_t BDCR;
	volatile uint32_t CSR;
	uint32_t RESERVED7[2];
	volatile uint32_t SSCGR;
	volatile uint32_t PLLI2S_CFGR;
	uint32_t RESERVED8;
	volatile uint32_t DCKCFGR;
} RCC_RegDef_t;

typedef struct
{
	volatile uint32_t IMR;
	volatile uint32_t EMR;
	volatile uint32_t RTSR;
	volatile uint32_t FTSR;
	volatile uint32_t SWIER;
	volatile uint32_t PR;
} EXTI_RegDef_t;

typedef struct
{
	volatile uint32_t MEMRMP;
	volatile uint32_t PMC;
	volatile uint32_t EXTICR[4];
	uint8_t Reserverd1[2];
	volatile uint32_t CMPCR;

}SYSCFG_RegDef_t;

typedef struct
{
	volatile uint32_t CR1;
	volatile uint32_t CR2;
	volatile uint32_t SR;
	volatile uint32_t DR;
	volatile uint32_t CRCPR;
	volatile uint32_t RXCRC;
	volatile uint32_t TXCRCR;
	volatile uint32_t I2SCFGR;
	volatile uint32_t I2SPR;
}SPI_RegDef_t;

typedef struct
{
	volatile uint32_t CR1;
	volatile uint32_t CR2;
	volatile uint32_t OAR1;
	volatile uint32_t OAR2;
	volatile uint32_t DR;
	volatile uint32_t SR1;
	volatile uint32_t SR2;
	volatile uint32_t CCR;
	volatile uint32_t TRIISE;
	volatile uint32_t FLTR;

}I2C_RegDef_t;

typedef struct
{
	volatile uint32_t SR;
	volatile uint32_t DR;
	volatile uint32_t BRR;
	volatile uint32_t CR1;
	volatile uint32_t CR2;
	volatile uint32_t CR3;
	volatile uint32_t GTPR;

}USART_RegDef_t;

#define GPIOA		((GPIO_RegDef_t*)GPIOA_BASEADDR)
#define GPIOB		((GPIO_RegDef_t*)GPIOB_BASEADDR)
#define GPIOC		((GPIO_RegDef_t*)GPIOC_BASEADDR)
#define GPIOD		((GPIO_RegDef_t*)GPIOD_BASEADDR)
#define GPIOE		((GPIO_RegDef_t*)GPIOE_BASEADDR)
#define GPIOH		((GPIO_RegDef_t*)GPIOH_BASEADDR)

#define RCC 		((RCC_RegDef_t*)RCC_BASEADDR)

#define EXTI 		((EXTI_RegDef_t*)EXTI_BASEADDR)

#define SYSCFG		((SYSCFG_RegDef_t*)SYSCFG_BASEADDR)

#define SPI1			((SPI_RegDef_t*)SPI1_BASEADDR)
#define SPI2			((SPI_RegDef_t*)SPI2_BASEADDR)
#define SPI3			((SPI_RegDef_t*)SPI3_BASEADDR)
#define SPI4			((SPI_RegDef_t*)SPI4_BASEADDR)

#define I2C1			((I2C_RegDef_t*)I2C1_BASEADDR)
#define I2C2			((I2C_RegDef_t*)I2C2_BASEADDR)
#define I2C3			((I2C_RegDef_t*)I2C3_BASEADDR)

#define USART1			((USART_RegDef_t*)USART1_BASEADDR)
#define USART2			((USART_RegDef_t*)USART2_BASEADDR)
#define USART6			((USART_RegDef_t*)USART6_BASEADDR)

/*PERIPHERAL CLOCK ENABLE*/

#define GPIOA_PCLK_EN() 	(RCC->AHB1ENR |= (1 << 0))
#define GPIOB_PCLK_EN() 	(RCC->AHB1ENR |= (1 << 1))
#define GPIOC_PCLK_EN() 	(RCC->AHB1ENR |= (1 << 2))
#define GPIOD_PCLK_EN() 	(RCC->AHB1ENR |= (1 << 3))
#define GPIOE_PCLK_EN() 	(RCC->AHB1ENR |= (1 << 4))
#define GPIOH_PCLK_EN() 	(RCC->AHB1ENR |= (1 << 5))

#define I2C1_PCLK_EN()      (RCC->APB1ENR |= (1 << 21))
#define I2C2_PCLK_EN()      (RCC->APB1ENR |= (1 << 22))
#define I2C3_PCLK_EN()      (RCC->APB1ENR |= (1 << 23))

#define SPI1_PCLK_EN() 	    (RCC->APB2ENR |= (1 << 12))

#define USART1_PCLK_EN() 	(RCC->APB2ENR |= (1 << 4))

#define SYSCFG_PCLK_EN() 	(RCC->APB2ENR |= (1 << 14))

#define SPI1_PCLK_EN()		(RCC->APB2ENR |= (1 << 12))
#define SPI2_PCLK_EN()		(RCC->APB1ENR |= (1 << 14))
#define SPI3_PCLK_EN()		(RCC->APB1ENR |= (1 << 15))
#define SPI4_PCLK_EN()		(RCC->APB2ENR |= (1 << 13))

/*PERIPHERAL CLOCK DISABLE*/
#define GPIOA_PCLK_DI() 	(RCC->AHB1ENR &= ~(1 << 0))
#define GPIOB_PCLK_DI() 	(RCC->AHB1ENR &= ~(1 << 1))
#define GPIOC_PCLK_DI() 	(RCC->AHB1ENR &= ~(1 << 2))
#define GPIOD_PCLK_DI() 	(RCC->AHB1ENR &= ~(1 << 3))
#define GPIOE_PCLK_DI() 	(RCC->AHB1ENR &= ~(1 << 4))
#define GPIOH_PCLK_DI() 	(RCC->AHB1ENR &= ~(1 << 5))

#define I2C1_PCLK_DI()      (RCC->APB1ENR &= ~(1 << 21))
#define I2C2_PCLK_DI()      (RCC->APB1ENR &= ~(1 << 22))
#define I2C3_PCLK_DI()      (RCC->APB1ENR &= ~(1 << 23))

#define SPI1_PCLK_DI() 	    (RCC->APB2ENR &= ~(1 << 12))

#define USART1_PCLK_DI() 	(RCC->APB2ENR &= ~(1 << 4))

#define SYSCFG_PCLK_DI() 	(RCC->APB2ENR &= ~(1 << 14))

#define SPI1_PCLK_DI()		(RCC->APB2ENR &= ~(1 << 12))
#define SPI2_PCLK_DI()		(RCC->APB1ENR &= ~(1 << 14))
#define SPI3_PCLK_DI()		(RCC->APB1ENR &= ~(1 << 15))
#define SPI4_PCLK_DI()		(RCC->APB2ENR &= ~(1 << 13))





//some generic macros
#define ENABLE 			1
#define DISABLE 		0
#define SET 			ENABLE
#define RESET 			DISABLE
#define GPIO_PIN_SET	SET
#define GPIO_PIN_RESET  RESET
#define FLAG_RESET 		RESET
#define FLAG_SET		SET

// Macros to reset the gpiox peripherals
/*after writing zero you need to make them into default state else it will stay in reset writing anything
 * to the concerned registers will not have any effect
 */
#define GPIOA_REG_RESET()	do{ RCC->AHB1RSTR |= (0x1 << 0); (RCC->AHB1RSTR &= ~(0x1 << 0));} while(0)
#define GPIOB_REG_RESET()	do{ RCC->AHB1RSTR |= (0x1 << 1); (RCC->AHB1RSTR &= ~(0x1 << 1));} while(0)
#define GPIOC_REG_RESET()	do{ RCC->AHB1RSTR |= (0x1 << 2); (RCC->AHB1RSTR &= ~(0x1 << 2));} while(0)
#define GPIOD_REG_RESET()	do{ RCC->AHB1RSTR |= (0x1 << 3); (RCC->AHB1RSTR &= ~(0x1 << 3));} while(0)
#define GPIOE_REG_RESET()	do{ RCC->AHB1RSTR |= (0x1 << 4); (RCC->AHB1RSTR &= ~(0x1 << 4));} while(0)
#define GPIOH_REG_RESET()	do{ RCC->AHB1RSTR |= (0x1 << 5); (RCC->AHB1RSTR &= ~(0x1 << 5));} while(0)

#define GPIO_BASEADDR_TO_CODE(x) 	((x == GPIOA) ? 0 :\
									 (x == GPIOB) ? 1 :\
									 (x == GPIOC) ? 2 :\
									 (x == GPIOD) ? 3 :\
									 (x == GPIOE) ? 4 :\
									 (x == GPIOH) ? 5:0)

// MACROS TO IRQ NUMBERS

#define IRQ_NO_EXTI0 			6
#define IRQ_NO_EXTI1 			7
#define IRQ_NO_EXTI2 			8
#define IRQ_NO_EXTI3 			9
#define IRQ_NO_EXTI4 			10
#define IRQ_NO_EXTI9_5 			23
#define IRQ_NO_EXTI15_10 		40

#define IRQ_NO_SPI1				35
#define IRQ_NO_SPI2				36
#define IRQ_NO_SPI3				51
#define IRQ_NO_SPI4				84
#define IRQ_NO_SPI5				85

#define IRQ_NO_I2C1_EV			31
#define IRQ_NO_I2C1_ER			32
#define IRQ_NO_I2C2_EV			33
#define IRQ_NO_I2C2_ER			34
#define IRQ_NO_I2C3_EV			72
#define IRQ_NO_I2C3_ER			73

#define IRQ_NO_USART1			37
#define IRQ_NO_USART2			38
#define IRQ_NO_USART6			71


#define NVIC_IRQ_PRI0 			0
#define NVIC_IRQ_PRI15 			15

//BIT POSITION DEFINATION OF SPI PERIPHERALS

#define SPI_CR1_CPHA			0
#define SPI_CR1_CPOL			1
#define SPI_CR1_MSTR			2
#define SPI_CR1_BR				3
#define SPI_CR1_SPE				6
#define SPI_CR1_LSBFIRST		7
#define SPI_CR1_SSI				8
#define SPI_CR1_SSM				9
#define SPI_CR1_RXONLY			10
#define SPI_CR1_DFF				11
#define SPI_CR1_CRCNEXT			12
#define SPI_CR1_CRCEN			13
#define SPI_CR1_BIDIOE			14
#define SPI_CR1_BIDIMODE		15

#define SPI_CR2_RXDMAEN       0
#define SPI_CR2_TXDMAEN       1
#define SPI_CR2_SSOE          2
#define SPI_CR2_FRF           4
#define SPI_CR2_ERRIE         5
#define SPI_CR2_RXNEIE        6
#define SPI_CR2_TXEIE         7

#define SPI_SR_RXNE        0  // Receive buffer not empty
#define SPI_SR_TXE         1  // Transmit buffer empty
#define SPI_SR_CHSIDE      2  // Channel side (used in I2S mode)
#define SPI_SR_UDR         3  // Underrun flag
#define SPI_SR_CRCERR      4  // CRC error flag
#define SPI_SR_MODF        5  // Mode fault
#define SPI_SR_OVR         6  // Overrun flag
#define SPI_SR_BSY         7  // Busy flag
#define SPI_SR_FRE         8  // TI frame

// Bit position defination of i2c peripheral

#define I2C_CR1_PE            0  // Peripheral enable
#define I2C_CR1_SMBUS         1  // SMBus mode
#define I2C_CR1_SMBTYPE       3  // SMBus type
#define I2C_CR1_ENARP         4  // ARP enable
#define I2C_CR1_ENPEC         5  // PEC enable
#define I2C_CR1_ENGC          6  // General call enable
#define I2C_CR1_NOSTRETCH     7  // Clock stretching disable (Slave mode)
#define I2C_CR1_START         8  // Start generation
#define I2C_CR1_STOP          9  // Stop generation
#define I2C_CR1_ACK           10 // Acknowledge enable
#define I2C_CR1_POS           11 // Acknowledge/PEC Position (for data reception)
#define I2C_CR1_PEC           12 // PEC Request
#define I2C_CR1_ALERT         13 // SMBus alert
#define I2C_CR1_SWRST         15 // Software reset

#define I2C_CR2_FREQ          0  // Bits 5:0 - Peripheral clock frequency
#define I2C_CR2_ITERREN       8  // Error interrupt enable
#define I2C_CR2_ITEVTEN       9  // Event interrupt enable
#define I2C_CR2_ITBUFEN       10 // Buffer interrupt enable
#define I2C_CR2_DMAEN         11 // DMA requests enable
#define I2C_CR2_LAST          12 // DMA last transfer

#define I2C_SR1_SB            0  // Start bit (Master mode)
#define I2C_SR1_ADDR          1  // Address sent (Master) / matched (Slave)
#define I2C_SR1_BTF           2  // Byte transfer finished
#define I2C_SR1_ADD10         3  // 10-bit header sent (Master)
#define I2C_SR1_STOPF         4  // Stop detection (Slave)
#define I2C_SR1_RXNE          6  // Data register not empty (receivers)
#define I2C_SR1_TXE           7  // Data register empty (transmitters)
#define I2C_SR1_BERR          8  // Bus error
#define I2C_SR1_ARLO          9  // Arbitration lost
#define I2C_SR1_AF            10 // Acknowledge failure
#define I2C_SR1_OVR           11 // Overrun/Underrun
#define I2C_SR1_PECERR        12 // PEC Error in reception
#define I2C_SR1_TIMEOUT       14 // Timeout or Tlow error
#define I2C_SR1_SMBALERT      15 // SMBus alert

#define I2C_SR2_MSL           0  // Master/slave
#define I2C_SR2_BUSY          1  // Bus busy
#define I2C_SR2_TRA           2  // Transmitter/receiver
#define I2C_SR2_GENCALL       4  // General call address (Slave)
#define I2C_SR2_SMBDEFAULT    5  // SMBus device default address (Slave)
#define I2C_SR2_SMBHOST       6  // SMBus host header (Slave)
#define I2C_SR2_DUALF         7  // Dual flag (Slave)
#define I2C_SR2_PEC           8  // Packet error checking register (8 bits: 15:8)

#define I2C_CCR_CCR           0  // Bits 11:0 - Clock control
#define I2C_CCR_DUTY          14 // Fast mode duty cycle
#define I2C_CCR_FS            15 // I2C master mode selection


#define USART_CR1_SBK          0  // Send Break
#define USART_CR1_RWU          1  // Receiver wakeup
#define USART_CR1_RE           2  // Receiver enable
#define USART_CR1_TE           3  // Transmitter enable
#define USART_CR1_IDLEIE       4  // IDLE interrupt enable
#define USART_CR1_RXNEIE       5  // RXNE interrupt enable
#define USART_CR1_TCIE         6  // Transmission complete interrupt enable
#define USART_CR1_TXEIE        7  // TXE interrupt enable
#define USART_CR1_PEIE         8  // PE interrupt enable
#define USART_CR1_PS           9  // Parity selection
#define USART_CR1_PCE          10 // Parity control enable
#define USART_CR1_WAKE         11 // Wakeup method
#define USART_CR1_M            12 // Word length
#define USART_CR1_UE           13 // USART enable
#define USART_CR1_OVER8        15 // Oversampling mode

#define USART_CR2_ADD          0  // [3:0] Address of the USART node
#define USART_CR2_LBDL         5  // LIN break detection length
#define USART_CR2_LBDIE        6  // LIN break detection interrupt enable
#define USART_CR2_LBCL         8  // Last bit clock pulse
#define USART_CR2_CPHA         9  // Clock phase
#define USART_CR2_CPOL         10 // Clock polarity
#define USART_CR2_CLKEN        11 // Clock enable
#define USART_CR2_STOP         12 // [13:12] STOP bits
#define USART_CR2_LINEN        14 // LIN mode enable

#define USART_CR3_EIE          0  // Error interrupt enable
#define USART_CR3_IREN         1  // IrDA mode enable
#define USART_CR3_IRLP         2  // IrDA low-power
#define USART_CR3_HDSEL        3  // Half-duplex selection
#define USART_CR3_NACK         4  // Smartcard NACK enable
#define USART_CR3_SCEN         5  // Smartcard mode enable
#define USART_CR3_DMAR         6  // DMA enable receiver
#define USART_CR3_DMAT         7  // DMA enable transmitter
#define USART_CR3_RTSE         8  // RTS enable
#define USART_CR3_CTSE         9  // CTS enable
#define USART_CR3_CTSIE        10 // CTS interrupt enable
#define USART_CR3_ONEBIT       11 // One sample bit method enable


#define USART_SR_PE            0  // Parity error
#define USART_SR_FE            1  // Framing error
#define USART_SR_NE            2  // Noise error flag
#define USART_SR_ORE           3  // Overrun error
#define USART_SR_IDLE          4  // IDLE line detected
#define USART_SR_RXNE          5  // Read data register not empty
#define USART_SR_TC            6  // Transmission complete
#define USART_SR_TXE           7  // Transmit data register empty
#define USART_SR_LBD           8  // LIN break detection flag
#define USART_SR_CTS           9  // CTS flag




#include "stm32f411xx_gpio_driver.h"
#include "stm32f411xx_spi_driver.h"
#include "stm32f411xx_i2c_driver.h"
#include "stm32f411xx_usart_driver.h"
#include "stm32f411xx_rcc_driver.h"


#endif /* INC_STM32F411XX_H_ */
