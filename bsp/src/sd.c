/*
 * sd.c
 *
 *  Created on: Oct 15, 2026
 *      Author: yan
 */


/*
 * Initialize SDMMC peripheral
 * PC[8..11] = DAT[0-3]
 * PC12 = CLK
 * PD2 = CMD
 */

#include "sd.h"

void SD_Init(void) {
	// Enable GPIOC and GPIOD clocks
	RCC->AHB2ENR |= RCC_AHB2ENR_GPIOCEN | RCC_AHB2ENR_GPIODEN;

	/* GPIO configuration
	 * ------------------
	 * Very high speed
	 * Alternate function 12
	 * Push-pull
	 * No pull-up/down resistor
	 */

   	GPIOC->MODER &= 0xFC00FFFF; // Reset PC[8..12] modes
  	GPIOC->MODER |= 0x02AA0000; // Set PC[8..12] as AF
	GPIOD->MODER &= ~GPIO_MODER_MODE2_Msk; // Reset PD2 mode
	GPIOD->MODER |= 0x2 << GPIO_MODER_MODE2_Pos; // Set PD2 to AF mode

	GPIOC->OSPEEDR |= 0x03FF0000; // Set PC[8..12] speed to very high
	GPIOD->OSPEEDR |= 0x3 << GPIO_OSPEEDR_OSPEED2_Pos; // Set PD2 speed to very high

	GPIOC->AFR[1] &= 0xFC00FFFF; // Reset PC[8..12] AF
	GPIOC->AFR[1] |= 0x02AA0000; // Set PC[8..12] to AF12
	GPIOD->AFR[0] &= 0xFFFFFFCF; // Reset PD2 AF
	GPIOD->AFR[0] |= 0x00000020; // Set PD2 to AF12

	/* SDMMC configuration */

	SDMMC1->CLKCR |= (SDMMC_CLKCR_BYPASS | SDMMC_CLKCR_HWFC_EN);
	SDMMC1->POWER |= SDMMC_POWER_PWRCTRL; // Power-on

}
