/*
 * lps25hb.h
 *
 *  Created on: Dec 7, 2026
 *      Author: yan
 */

#ifndef INC_LPS25HB_H_
#define INC_LPS25HB_H_


// Reference registers

#define LPS25HB_REF_P_XL_Pos 			0x08U;
#define LPS25HB_REF_P_L_Pos 			0x09U;
#define LPS25HB_REF_P_X_Pos 			0x0AU;


// Who I am register

#define LPS25HB_WHO_I_AM_Pos			0x0FU;


// Resolution register

#define LPS25HB_RES_CONF_Pos			0x10U;


// Control register 1

#define LPS25HB_CRTL_REG1_Pos			0x20U;
#define LPS25HB_CTRL_REG1				0xFF << 0x20U;

#define LPS25HB_CRTL_REG1_PD_Pos		0x27;
#define LPS25HB_CTRL_REG1_PD			0x80 << 0x20U;

#define LPS25HB_CRTL_REG1_ODR_Pos		0x25;
#define LPS25HB_CTRL_REG1_ODR			0x70 << 0x20U;

#define LPS25HB_CRTL_REG1_DIFF_EN_Pos	0x24;
#define LPS25HB_CTRL_REG1_DIFF_EN		0x08 << 0x20U;

#define LPS25HB_CRTL_REG1_BDU_Pos		0x23;
#define LPS25HB_CTRL_REG1_BDU			0x04 << 0x20U;

#define LPS25HB_CRTL_REG1_RESET_AZ_Pos	0x21;
#define LPS25HB_CTRL_REG1_RESET_AZ		0x02 << 0x20U;

#define LPS25HB_CRTL_REG1_SIM_Pos		0x20;
#define LPS25HB_CTRL_REG1_SIM			0x01 << 0x20U;


#endif /* INC_LPS25HB_H_ */
