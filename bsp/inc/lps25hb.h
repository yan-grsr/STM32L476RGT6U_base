/*
 * lps25hb.h
 *
 *  Created on: Dec 7, 2026
 *      Author: yan
 */

#ifndef INC_LPS25HB_H_
#define INC_LPS25HB_H_

#include "main.h"

#define LPS25HB_ADDR 0x5DU
#define LPS25HB_CTRL_REG_1_ADDR 0x20U
#define LPS25HB_CTRL_REG_2_ADDR 0x21U
#define LPS25HB_STATUS_REG_ADDR 0x27U
#define LPS25HB_PRESS_OUT_XL_ADDR 0x28U
#define LPS25HB_TEMP_OUT_L_ADDR 0x2BU
#define LPS25HB_STATUS_REG_P_DA 0x02
#define LPS25HB_STATUS_REG_T_DA 0x01


/*
 * Description : 	Initialize the sensor in one-shot mode
 * Input : 			None
 * Output : 		None
 *
 */

void LPS25HB_Init(void);


/*
 * Description : 	Read the pressure count
 * Input : 			None
 * Output : 		uint32_t
 *
 */

uint32_t LPS25HB_Read_Pressure_Raw(void);


/*
 * Description : 	Read the pressure count
 * Input : 			None
 * Output : 		uint32_t
 *
 */

float LPS25HB_Read_Pressure_hPa(void);


/*
 * Description : 	Read the pressure count
 * Input : 			None
 * Output : 		uint32_t
 *
 */

uint32_t LPS25HB_Read_Temperature_Raw(void);


/*
 * Description : 	Read the pressure count
 * Input : 			None
 * Output : 		uint32_t
 *
 */

float LPS25HB_Read_Temperature_degC(void);

#endif /* INC_LPS25HB_H_ */
