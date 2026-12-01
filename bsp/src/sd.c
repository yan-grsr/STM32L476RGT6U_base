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

	/* SDIO configuration */

	/* Step 1 : Identification */

}


/*
 * For the SD I/O card, the registration process is accomplished as follows:
 * 1. The bus is activated.
 * 2. The SDMMC card host sends IO_SEND_OP_COND (CMD5).
 * 3. The cards respond with the contents of their operation condition registers.
 * 4. The incompatible cards are set to the inactive state.
 * 5. The SDMMC card host issues SET_RELATIVE_ADDR (CMD3) to an active card with
 * an address. This new address is called the relative card address (RCA); it is shorter
 * than the CID and addresses the card. The assigned card changes to the Standby state.
 * The SDMMC card host can reissue this command to change the RCA. The RCA of the
 * card is the last assigned value.
 */

/*
void SD_Identification(void){
	SDMMC_
}

void SD_Command(){

}

void SD_Read(){

}*/
