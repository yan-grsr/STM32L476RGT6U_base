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

	// PLL drive SDDMCCLK at 48 MHz
	PLL_Init();

	/* GPIO configuration
	 * ------------------
	 * Very high speed
	 * Alternate function 12
	 * Push-pull
	 * No pull-up/down resistor
	 */

	// Enable GPIOC and GPIOD clocks
	RCC->AHB2ENR |= (RCC_AHB2ENR_GPIOCEN | RCC_AHB2ENR_GPIODEN);

   	GPIOC->MODER &= ~0x03FF0000; // Reset PC[8..12] modes
  	GPIOC->MODER |= 0x02AA0000; // Set PC[8..12] as AF
	GPIOD->MODER &= ~GPIO_MODER_MODE2_Msk; // Reset PD2 mode
	GPIOD->MODER |= 0x2 << GPIO_MODER_MODE2_Pos; // Set PD2 to AF mode

	GPIOC->OSPEEDR |= 0x03FF0000; // Set PC[8..12] speed to very high
	GPIOD->OSPEEDR |= 0x3 << GPIO_OSPEEDR_OSPEED2_Pos; // Set PD2 speed to very high

	GPIOC->AFR[1] &= ~0x000FFFFF; // Reset PC[8..12] AF
	GPIOC->AFR[1] |= 0x000CCCCC; // Set PC[8..12] to AF12
	GPIOD->AFR[0] &= ~0x00000F00; // Reset PD2 AF
	GPIOD->AFR[0] |= 0x00000C00; // Set PD2 to AF12


	/* SDMMC configuration */

	RCC->APB2ENR |= RCC_APB2ENR_SDMMC1EN;

	// Reset CLKCR register
	SDMMC1->CLKCR &= 0x00000000;

	// Identification mode require f(SDMMC_CK) = 400 kHz
	// f(SDMMC_CK) = f(SDDMCCLK) / (CLKDIV + 2) => CLKDIV = 118
	SDMMC1->CLKCR |= 118 << SDMMC_CLKCR_CLKDIV_Pos;

	// Enable SDDMC_CK
	SDMMC1->CLKCR |= SDMMC_CLKCR_CLKEN;

	// Power-on
	SDMMC1->POWER |= SDMMC_POWER_PWRCTRL; // Power-on

}

void SD_Send_Cmd(uint8_t cmd_index, uint32_t arg){
	SDMMC1->ARG &= 0x00000000; // Reset ARG
	SDMMC1->CMD &= 0x00000000; // Reset CMD

	SDMMC1->ARG |= arg;
	SDMMC1->CMD |= cmd_index;

	SDMMC1->CMD |= SDMMC_CMD_CPSMEN;
}
