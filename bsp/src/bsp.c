/*
 * bsp.c
 *
 *  Created on: Oct 1, 2026
 *      Author: yan
 */

#include "bsp.h"
#include "main.h"

//----------------------//
// 		  Clock	    	//
//----------------------//


/*
 * Description : 	Initialize SYSCLK at X Mhz from X
 * Parameters :
 * Returns :
*/

void SystemClock_Init(void){
	// Default config at 4MHz is good enough
	// I will write the function later if needed
}


/*
 * Description : 	Initialize PLL48M1CLK at 48 MHz for USB, RNG and SDMMC peripherals
 * Parameters :
 * Returns :
*/

void PLL_Init(void){
	// Disable PLL
	RCC->CR &= ~RCC_CR_PLLON;

	// Wait until PLLRDY is cleared
	while((RCC->CR & RCC_CR_PLLRDY) == RCC_CR_PLLRDY);

	// Change the PLL settings
	RCC->PLLCFGR &= 0x00001000; // Reset PLL

	// Set MSI as PLL input clock
	RCC->PLLCFGR |= 1;
	/*
	 * f(VCO output clock) = f(PLL clock input)  * (PLLN / PLLM)
	 * f(PLL48M1CLK) = f(VCO output clock) / PLLQ
	 * In this case PLL is driven by the MSI clock at 4 MHz
	 * PLLQ = 2 (0b00), PLLM = 1 (0b000) and PLLN = 24 (0b00011000)
	 */

	// PLLQ and PLLM are already set
	RCC->PLLCFGR |= 0x18 << RCC_PLLCFGR_PLLN_Pos;

	// Enable PLL
	RCC->CR |= RCC_CR_PLLON;

	// Enable PLL48M1CLK
	RCC->PLLCFGR |= RCC_PLLCFGR_PLLQEN;

	// Select PLL48M1CLK as UBS, RNG and SDMMC input clock
	RCC->CCIPR &= ~RCC_CCIPR_CLK48SEL;
	RCC->CCIPR |= 2 << RCC_CCIPR_CLK48SEL_Pos;

}

//----------------------//
// 			LED			//
//----------------------//


/*
 * Description : 	Initialize LED2 on PA5
 * Parameters :
 * Returns :
*/

void LED_Init(void) {
	// Start GPIOA clock
	RCC->AHB2ENR |= RCC_AHB2ENR_GPIOAEN;

	// Configure PA5 (LED) as an GPIO output
	GPIOA->MODER &= ~GPIO_MODER_MODE5_Msk; // Set MODE5 to 00
	GPIOA->MODER |= (0x01 << GPIO_MODER_MODE5_Pos); // Set MODE5 to 01 (GPIO output)

	// Set to low speed
	GPIOA->OSPEEDR &= ~GPIO_OSPEEDR_OSPEED5_Msk; // Set OSPEEDR to 00

	// Pull-up
	GPIOA->PUPDR &= ~GPIO_PUPDR_PUPD5_Msk;
	GPIOA->PUPDR |= (0x1 << GPIO_PUPDR_PUPD5_Pos);
}


/*
 * Description : 	Toggle the LED
 * Parameters :
 * Returns :
*/

void LED_Toggle(void) {
	// Toggle bit 5 of the output register (PA5 / LED)
	GPIOA->ODR ^= GPIO_ODR_OD5;
}

/*
 * Description : 	Turn the LED on
 * Parameters :
 * Returns :
*/

void LED_On(void) {
	GPIOA->ODR = GPIO_BSRR_BS5;
}


/*
 * Description : 	Turn the LED off
 * Parameters :
 * Returns :
*/

void LED_Off(void) {
	GPIOA->ODR = GPIO_BSRR_BR5;
}


//----------------------//
// 		PUSH BUTTON		//
//----------------------//


/*
 * Description : 	Initialize the button on PC13
 * Parameters :
 * Returns :
*/

void Button_Init(void) {
	// Start GPIOC clock
	RCC->AHB2ENR |= RCC_AHB2ENR_GPIOCEN;

	// Configure PC13 as an GPIO input
	GPIOC->MODER &= ~GPIO_MODER_MODE13_Msk; // Set MODE13 to 00 (GPIO input)

	// Pull-up
	GPIOC->PUPDR &= ~(GPIO_PUPDR_PUPD13_Msk);
	GPIOC->PUPDR |= (0x1 << GPIO_PUPDR_PUPD13_Pos);
}



/*
 * Description : 	Read the button state
 * Parameters :
 * Returns :		1 if pushed
 * 					else 0
*/

uint8_t Button_Get_State(void) {
	return (GPIOC->IDR & GPIO_IDR_ID13) != GPIO_IDR_ID13;
}


//----------------------//
// 		   UART2		//
//----------------------//


/*
 * Description : 	Initialize USART2 at 9600 bauds/s
 * 					PA2 = RX
 * 					PA3 = TX
 * Parameters :
 * Returns :
 */

void USART2_Init(void) {
	// Start GPIOA clock
	RCC->AHB2ENR |= RCC_AHB2ENR_GPIOAEN;

	// Configure PA2 and PA3
	GPIOA->MODER &= ~(GPIO_MODER_MODE2_Msk | GPIO_MODER_MODE3_Msk); // Set MODE2 to 00
	GPIOA->MODER |= (0x2 << GPIO_MODER_MODE2_Pos) | (0x2 << GPIO_MODER_MODE3_Pos); // Set MODE2 to 10 (AF)

	// Pull-up
	GPIOA->PUPDR &= ~(GPIO_PUPDR_PUPD2_Msk | GPIO_PUPDR_PUPD3_Msk);
	GPIOA->PUPDR |= (0x1 << GPIO_PUPDR_PUPD2_Pos) | (0x1 << GPIO_PUPDR_PUPD3_Pos);

	// AF7
	GPIOA->AFR[0] &= ~(0x0000FF00);
	GPIOA->AFR[0] |=  (0x00007700);


	// Configure UART2

	// Start UART2 clock
	RCC->APB1ENR1 |= RCC_APB1ENR1_USART2EN;

	// Set SYSCLK as uart2 clock f = 4MHz
	RCC->CCIPR &= ~RCC_CCIPR_USART2SEL_Msk;
	RCC->CCIPR |= (0x1 << RCC_CCIPR_USART2SEL_Pos);

	USART2->CR1 |= USART_CR1_OVER8;
	USART2->CR1 |= USART_CR1_TE;
	USART2->CR1 |= USART_CR1_RE;

	// BRR = 2*f/bdr = 2 * 4 *10^6 / 115200 = 69.444
	// BRR = 2*f/bdr = 2 * 4 *10^6 / 9600 = 833.333
	// UART2 at 9600 baud/s
	USART2->BRR = 833;

	// Enable USART2
	USART2->CR1 |= USART_CR1_UE;

}


//----------------------//
// 			I2C3		//
//----------------------//


/*
 * Description : 	Initialize I2C3 peripheral at 100 kHz
 * 					PC0 = SCL
 * 					PC1 = SDA
 * Parameters :
 * Returns :
 */

void I2C3_Init(void) {
	// Enable GPIOC clock
	RCC->AHB2ENR |= RCC_AHB2ENR_GPIOCEN;

	// Set PC0 and PC1 as SCL and SDA

	GPIOC->MODER &= ~(GPIO_MODER_MODE0_Msk | GPIO_MODER_MODE1_Msk);
	GPIOC->MODER |= (0x2 << GPIO_MODER_MODE0_Pos | 0x2 << GPIO_MODER_MODE1_Pos);

	// Setup Open-Drain
	GPIOC->OTYPER |= GPIO_OTYPER_OT_0 | GPIO_OTYPER_OT_1;

	// Set to very high speed
	GPIOC->OSPEEDR &= ~(GPIO_OSPEEDR_OSPEED0_Msk | GPIO_OSPEEDR_OSPEED1_Msk); // Set OSPEEDR to 00
	GPIOC->OSPEEDR |= (0x3 << GPIO_OSPEEDR_OSPEED0_Pos) | (0x3 << GPIO_OSPEEDR_OSPEED1_Pos);

	// Do not use the internal pull up resistors , they are to big. Use 1 kOhms resistors instead
	GPIOC->PUPDR &= ~(GPIO_PUPDR_PUPD0_Msk | GPIO_PUPDR_PUPD1_Msk);
	//GPIOC->PUPDR |= (0x1 << GPIO_PUPDR_PUPD0_Pos) | (0x1 << GPIO_PUPDR_PUPD1_Pos);

	// AF4
	GPIOC->AFR[0] &= ~(0x000000FF);
	GPIOC->AFR[0] |=  (0x00000044);

	// Use SYSCLK as I2C3 clock | f = 4MHz
	RCC->CCIPR &= ~RCC_CCIPR_I2C3SEL_Msk;
	RCC->CCIPR |= (0x1 << RCC_CCIPR_I2C3SEL_Pos);

	// Enable I2C3 clock
	RCC->APB1ENR1 |= RCC_APB1ENR1_I2C3EN;

	// Make sure I2C3 is disabled
	I2C3->CR1 &= ~I2C_CR1_PE;

	// Reset I2C3 Configuration to default values
	I2C3->CR1 	  = 0x00000000;
	I2C3->CR2 	  = 0x00000000;
	I2C3->TIMINGR = 0x00000000;

	// Configure timing for fSCL = 100kHz, 50% duty cycle
	I2C3->TIMINGR |= ((1 - 1) <<I2C_TIMINGR_PRESC_Pos); // Clock prescaler
	I2C3->TIMINGR |= (20 << I2C_TIMINGR_SCLH_Pos);  // High half-period = 5µs
	I2C3->TIMINGR |= (20 << I2C_TIMINGR_SCLL_Pos);  // Low  half-period = 5µs

	// Enable 12C3
	I2C3->CR1 |= I2C_CR1_PE;

}


/*
 * Description : Reset I2C3
 * Parameters :
 * Returns :
 */

void I2C3_Reset(void){
	I2C3->CR1 &= ~I2C_CR1_PE;
	if ((I2C3->CR1 & I2C_CR1_PE) != I2C_CR1_PE) {}
	I2C3->CR1 |= I2C_CR1_PE;
}


/*
 * Description : Read a single or multiple bytes on I2C3 line as controller receiver
 * Parameters :
 * 				device_address : address of the slave device
 * 				register_address :
 * 				* buffer : pointer of the data buffer
 * 				nbytes : number of bytes to read
 * Returns : debug value
 */

uint8_t I2C3_READ(uint8_t device_address, uint8_t register_address, uint8_t * buffer, uint8_t nbytes){
	uint8_t n = 0;
	uint32_t timeout;

	I2C3->CR2 &= ~I2C_CR2_SADD_Msk;
	I2C3->CR2 |= device_address << 1U << I2C_CR2_SADD_Pos;

	I2C3->CR2 &= ~I2C_CR2_RD_WRN; // Write mode3

	I2C3->CR2 &= ~I2C_CR2_NBYTES;
	I2C3->CR2 |= 1 << I2C_CR2_NBYTES_Pos; // 1 byte for the slave address
	I2C3->CR2 &= ~I2C_CR2_AUTOEND;

	I2C3->CR2 |= I2C_CR2_START; // Start transaction

	// wait for acknowledgment
	timeout = 100000;
	while (((I2C3->ISR) & I2C_ISR_TXIS) != I2C_ISR_TXIS){
		timeout--;
		if (timeout == 0) {
			I2C3_STOP();
			return 1;
		}
	}

	if (nbytes > 1) {
		I2C3->TXDR = (register_address | 0x80); // Send the slave address
	}
	else {
		I2C3->TXDR = register_address; // Send the slave address
	}


	timeout = 100000;
	while (((I2C3->ISR) & I2C_ISR_TC) != I2C_ISR_TC){
		timeout--;
		if (timeout == 0) {
			I2C3_STOP();
			return 2;
		}
	}

	I2C3->CR2 |= I2C_CR2_RD_WRN; // Read mode
	I2C3->CR2 &= ~I2C_CR2_NBYTES_Msk; // Reset NBYTES register
	I2C3->CR2 |= nbytes << I2C_CR2_NBYTES_Pos; // Set NBYTES register
	I2C3->CR2 &= ~I2C_CR2_AUTOEND;
	I2C3->CR2 |= I2C_CR2_START; // Start transaction

	timeout = 100000;
	while (n < nbytes) {
		while ((I2C3->ISR & I2C_ISR_RXNE) != I2C_ISR_RXNE){
			timeout--;
			if (timeout == 0) {
				I2C3_STOP();
				return 3;
			}
		}
		*buffer = I2C3->RXDR;
		buffer++;
		n++;
	}

	I2C3_STOP();

	return 0 ;
}


/*
 * Description : Write a single or multiple bytes on the selected slave device memory as controller transmitter
 * Parameters :
 * 				device_address : address of the slave device
 * 				register_address :
 * 				* buffer : pointer of the data buffer
 * 				nbytes : number of bytes to write
 * Returns : debug value
 */

uint8_t I2C3_WRITE(uint8_t device_address, uint8_t register_address, uint8_t * buffer, uint8_t nbytes){
	uint8_t n = 0;
	uint32_t timeout;

	I2C3->CR2 &= ~I2C_CR2_SADD_Msk;
	I2C3->CR2 |= device_address <<1U << I2C_CR2_SADD_Pos;

	I2C3->CR2 &= ~I2C_CR2_RD_WRN; // Write mode

	I2C3->CR2 &= ~I2C_CR2_NBYTES;
	I2C3->CR2 |= (nbytes + 1) << I2C_CR2_NBYTES_Pos; // 1 byte for the register address + nbyte for the data
	I2C3->CR2 &= ~I2C_CR2_AUTOEND;

	I2C3->CR2 |= I2C_CR2_START; // Start transaction

	// wait for acknowledgment
	timeout = 100000;
	while (((I2C3->ISR) & I2C_ISR_TXIS) != I2C_ISR_TXIS){
		timeout--;
		if (timeout == 0) {
			I2C3_STOP();
			return 1;
		}
	}

	timeout = 100000;
	while (n < nbytes + 1) {
		if ((I2C3->ISR & I2C_ISR_NACKF) == I2C_ISR_NACKF) {
			I2C3_STOP();
			return 5;
		}
		while ((I2C3->ISR & I2C_ISR_TXE) != I2C_ISR_TXE){
			timeout--;
			if (timeout == 0) {
				I2C3_STOP();
				return 3;
			}
		}
		if (n == 0) {
			I2C3->TXDR = register_address & I2C_TXDR_TXDATA; // Send the slave address at first
		}
		else {
			I2C3->TXDR = (*buffer) & I2C_TXDR_TXDATA;
			buffer++;
		}

		n++;
	}

	// All bytes were sent, waiting for TC flag
	timeout = 100000;
	while (((I2C3->ISR) & I2C_ISR_TC) != I2C_ISR_TC){
		timeout--;
		if (timeout == 0) {
			I2C3_STOP();
			return 2;
		}
	}

	I2C3_STOP();
	return 0;
}


/*
 * Description : Stop transaction cleanly
 * Parameters :
 * Returns :
 */
void I2C3_STOP(void){
	uint32_t timeout = 100000;

	I2C3->CR2 |= I2C_CR2_STOP;
	while ((I2C3->ISR & I2C_ISR_STOPF) != I2C_ISR_STOPF){
		timeout--;
		if (timeout == 0) {
			return ;
		}
	}

	I2C3->ICR = I2C_ICR_STOPCF | I2C_ICR_NACKCF;
}
