/*
 * bsp.h
 *
 *  Created on: Oct 1, 2026
 *      Author: yan
 */

#ifndef INC_BSP_H_
#define INC_BSP_H_

#include "stm32l4xx.h"

//----------------------//
// 		  Clock	    	//
//----------------------//


/*
 * Description : 	Initialize PLL48M1CLK at 48 MHz for USB, RNG and SDMMC peripherals
 * Parameters :
 * Returns :
*/

void PLL_Init(void);


/*
 * Description : 	Initialize main clock at 4 Mhz
 * Parameters :
 * Returns :
*/

void SystemClock_Init(void);


//----------------------//
// 			LED			//
//----------------------//


/*
 * Description : 	Initialize LED2 on PA5
 * Parameters :
 * Returns :
*/

void LED_Init(void);


/*
 * Description : 	Toggle the LED
 * Parameters :
 * Returns :
*/

void LED_Toggle(void);


/*
 * Description : 	Turn the LED on
 * Parameters :
 * Returns :
*/

void LED_On(void);


/*
 * Description : 	Turn the LED off
 * Parameters :
 * Returns :
*/

void LED_Off(void);


//----------------------//
// 		PUSH BUTTON		//
//----------------------//


/*
 * Description : 	Initialize the button on PC13
 * Parameters :
 * Returns :
*/

void Button_Init(void);


/*
 * Description : 	Read the button state
 * Parameters :
 * Returns :		1 if pushed
 * 					else 0
*/

uint8_t Button_Get_State(void);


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

void USART2_Init(void);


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

void I2C3_Init(void);


/*
 * Description : Reset I2C3
 * Parameters :
 * Returns :
 */

uint8_t I2C3_READ(uint8_t device_address, uint8_t register_address, uint8_t * buffer, uint8_t nbytes);


/*
 * Description : Read a single or multiple bytes on I2C3 line as controller receiver
 * Parameters :
 * 				device_address : address of the slave device
 * 				register_address :
 * 				* buffer : pointer of the data buffer
 * 				nbytes : number of bytes to read
 * Returns : debug value
 */

uint8_t I2C3_WRITE(uint8_t device_address, uint8_t register_address, uint8_t * buffer, uint8_t nbytes);


/*
 * Description : Write a single or multiple bytes on the selected slave device memory as controller transmitter
 * Parameters :
 * 				device_address : address of the slave device
 * 				register_address :
 * 				* buffer : pointer of the data buffer
 * 				nbytes : number of bytes to write
 * Returns : debug value
 */

void I2C3_STOP(void);

#endif /* INC_BSP_H_ */
