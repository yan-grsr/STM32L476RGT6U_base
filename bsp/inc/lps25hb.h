/*
 * lps25hb.h
 *
 *  Created on: Dec 7, 2026
 *      Author: yan
 */

// Get I2C driver for STM32L476 at https://github.com/yan-grsr/STM32L476RGT6U_base

#ifndef INC_LPS25HB_H_
#define INC_LPS25HB_H_

#include "main.h"

#define LPS25HB_ADDR 				0x5DU	// Sensor address (SA0 = 1)
#define LPS25HB_CTRL_REG_1_ADDR 	0x20U	// Control register 1 address
#define LPS25HB_CTRL_REG_2_ADDR 	0x21U	// Control register 2 address
#define LPS25HB_STATUS_REG_ADDR 	0x27U	// Status register address
#define LPS25HB_PRESS_OUT_XL_ADDR 	0x28U	// PRESS_OUT_XL register address
#define LPS25HB_TEMP_OUT_L_ADDR 	0x2BU	// TEMP_OUT_L register address
#define LPS25HB_STATUS_REG_P_DA 	0x02	// P_DA bit mask in status register
											// Set to 1 when a pressure sample is available
#define LPS25HB_STATUS_REG_T_DA 	0x01	// T_DA bit mask in status register
											// Set to 1 when a temperature sample is available


/*
 * Description : 	Power on the LPS25HB sensor
 * Parameters :
 * Returns :
*/

void LPS25HB_On(void);


/*
 * Description : 	Power off the LPS25HB sensor
 * Parameters :
 * Returns :
*/

void LPS25HB_Off(void);


/*
 * Description : 	Configure the sensor in one-shot mode
 * Parameters :
 * Returns :
*/

void LPS25HB_Init(void);


/*
 * Description : 	Get the atmospheric pressure
 * Parameters :
 * Returns : 		Pressure count
*/

uint32_t LPS25HB_Read_Pressure_Raw(void);


/*
 * Description : 	Pressure count --> Pressure in hPa
 * Parameters :
 * Returns : 		Pressure in hPa
*/

float LPS25HB_Read_Pressure_hPa(void);


/*
 * Description : 	Get the raw temperature
 * Parameters :
 * Returns :		Temperature count
*/

int16_t LPS25HB_Read_Temperature_Raw(void);


/*
 * Description : 	Temperature count --> Temperature in degC
 * Parameters :
 * Returns :		Temperature in degC
*/

float LPS25HB_Read_Temperature_degC(void);

#endif /* INC_LPS25HB_H_ */
