/*
 * lps25hb.c
 *
 *  Created on: Dec 7, 2026
 *      Author: yan
 */

#include "lps25hb.h"


void LPS25HB_Init(void){
	uint8_t ctrl_reg_1_buffer;
	uint8_t ctrl_reg_2_buffer;
	ctrl_reg_1_buffer = 0x80;
	ctrl_reg_2_buffer = 0x01;
	I2C3_WRITE(LPS25HB_ADDR, LPS25HB_CTRL_REG_1_ADDR , &ctrl_reg_1_buffer, 1);
	I2C3_WRITE(LPS25HB_ADDR, LPS25HB_CTRL_REG_2_ADDR , &ctrl_reg_2_buffer, 1);
	return;
}


uint32_t LPS25HB_Read_Pressure_Raw(void){
	uint8_t pressure_buffer[3];
	uint8_t status_reg_buffer;

	LPS25HB_Init();

	while ((status_reg_buffer & LPS25HB_STATUS_REG_P_DA) != LPS25HB_STATUS_REG_P_DA){
		I2C3_READ(LPS25HB_ADDR, LPS25HB_STATUS_REG_ADDR, &status_reg_buffer, 1);
	}

	I2C3_READ(LPS25HB_ADDR, LPS25HB_PRESS_OUT_XL_ADDR, pressure_buffer, 3);
	return (uint32_t)(pressure_buffer[0] | pressure_buffer[1] << 8U | pressure_buffer[2] << 16U);
}


float LPS25HB_Read_Pressure_hPa(void){
	return LPS25HB_Read_Pressure_Raw()/4096;
}


uint32_t LPS25HB_Read_Temperature_Raw(void){
	uint8_t temperature_buffer[2];
	uint8_t status_reg_buffer;

	LPS25HB_Init();

	while ((status_reg_buffer & LPS25HB_STATUS_REG_T_DA) != LPS25HB_STATUS_REG_T_DA){
		I2C3_READ(LPS25HB_ADDR, LPS25HB_STATUS_REG_ADDR, &status_reg_buffer, 1);
	}

	I2C3_READ(LPS25HB_ADDR, LPS25HB_TEMP_OUT_L_ADDR, temperature_buffer, 2);
	return (uint32_t)(temperature_buffer[0] | temperature_buffer[1] << 8U);
}


float LPS25HB_Read_Temperature_degC(void){
	return 0.0; // The ratio between degC and raw isnt specified in the datasheet
}








