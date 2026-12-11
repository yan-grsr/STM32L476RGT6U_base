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
#include "main.h"


/*
 * Description : 	Power on the LPS25HB sensor
 * Parameters :
 * Returns :
*/

void SD_GPIO_Init(void) {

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


/*
 * Description : 	Power on the LPS25HB sensor
 * Parameters :
 * Returns :
*/

uint8_t SD_Identification(sd_card_t sd_card) {

	uint8_t err;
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

	/* Identification mode */

	// Card Reset
	err = SD_Send_Cmd(CMD0_GO_IDLE_STATE, 0x00000000, R0, sd_card);
	if (err != CMD_OK){
		my_printf("CMD0 err = %d\r\n",err);
		return err;
	}
	// Operating Condition Validation
	// Voltage range : arg[11:8] = 0b0001 <=> 2.7-3.6V
	// Check pattern : arg[7:0] = 0b00001110
	err = SD_Send_Cmd(CMD8_SEND_IF_COND, 0x0000010E, R7, sd_card);
	//err = SD_Send_Cmd(CMD0_GO_IDLE_STATE, 0x00000000, R0, sd_card);

	if (err != CMD_OK){
		my_printf("CMD8 err = %d\r\n",err);
		return err;
	}
	return CMD_OK;
}

/*
 * Description : 	Power on the LPS25HB sensor
 * Parameters :
 * Returns :
*/


uint8_t SD_Send_Cmd(uint8_t cmd_index, uint32_t arg, uint8_t resp_format, sd_card_t sd_card){

	uint8_t err;

	// handling response size
	uint8_t resp_size;
	if (resp_format == 0){
		resp_size = NO_RESP;
	}
	else if(resp_format == 2){
		resp_size = LONG_RESP;
	}
	else {
		resp_size = SHORT_RESP;
	}

	// Preparing the command
	// no data steaming => WAITPEND always 0
	SDMMC1->ARG &= 0x00000000; // Reset ARG
	SDMMC1->CMD &= 0x00000000; // Reset CMD

	SDMMC1->ARG |= arg;
	SDMMC1->CMD |= cmd_index;
	SDMMC1->CMD |= resp_size << SDMMC_CMD_WAITRESP_Pos;

	// Send the command
	SDMMC1->CMD |= SDMMC_CMD_CPSMEN;

	// Wait until the command is sent
	err = SD_Wait_Resp();
	if (err != CMD_OK)
	{
		return err;
	}
	else {
		SDMMC1->CMD &= ~SDMMC_CMD_CPSMEN;
		// Response handling
		switch (resp_format) {
			// No response
			case R0:
				if ((cmd_index == CMD0_GO_IDLE_STATE) | (cmd_index == CMD15_GO_INACTIVE_STATE)){
					return CMD_OK;
				}
				else {
					return UNSUPPORTED_RESP_FORMAT;
				}

			case R1:
				sd_card.card_status = SDMMC1->RESP1;
				return CMD_OK;

			// Returned only by CMD2, CMD9, CMD10
			case R2:
				if((cmd_index == CMD2_ALL_SEND_CID) | (cmd_index == CMD10_SEND_CID)){
					sd_card.CID[3] = SDMMC1->RESP1;
					sd_card.CID[2] = SDMMC1->RESP2;
					sd_card.CID[1] = SDMMC1->RESP3;
					sd_card.CID[0] = SDMMC1->RESP4;
					return CMD_OK;

				}
				else if(cmd_index == CMD9_SEND_CSD){
					sd_card.CSD[3] = SDMMC1->RESP1;
					sd_card.CSD[2] = SDMMC1->RESP2;
					sd_card.CSD[1] = SDMMC1->RESP3;
					sd_card.CSD[0] = SDMMC1->RESP4;
					return CMD_OK;
				}
				else {
					return UNSUPPORTED_RESP_FORMAT;
				}

			// Returned only by ACMD41
			case R3:
				if (cmd_index == ACMD41_SD_APP_OP_COND){
					sd_card.OCR = SDMMC1->RESP1;
					return CMD_OK;
				}
				else {
					return UNSUPPORTED_RESP_FORMAT;
				}

			// Not needed for SD memory card
			case R4:
				return UNSUPPORTED_RESP_FORMAT;

			// Not needed for SD memory card
			case R4b:
				return UNSUPPORTED_RESP_FORMAT;

			// Not needed for SD memory card
			case R5:
				return UNSUPPORTED_RESP_FORMAT;

			// Returned only by CMD3
			case R6:
				if (cmd_index == CMD3_SET_RELATIVE_ADDR){
					sd_card.RCA = SDMMC1->RESP1 << 16U;
					return CMD_OK;
				}
				else {
					return UNSUPPORTED_RESP_FORMAT;
				}

			case R7:
				if (cmd_index == CMD8_SEND_IF_COND){
					return CMD_OK;
				}
				else {
					return UNSUPPORTED_RESP_FORMAT;
				}

			default:
				return UNDEFINED_RESP_FORMAT;
		}
	}
}


/*
 * Description : 	Power on the LPS25HB sensor
 * Parameters :
 * Returns :
*/

uint8_t SD_Wait_Resp(void){
	uint32_t timeout = 1000000;

	// Wait until the response is received or a failure append
	while(((SDMMC1->STA & (SDMMC_STA_CMDSENT | SDMMC_STA_CMDREND)) == RESET) && (timeout > 0)){
		// Check for timeout
		if ((SDMMC1->STA & SDMMC_STA_CTIMEOUT) == SDMMC_STA_CTIMEOUT){
			// Clear flags
			SDMMC1->ICR = CLEAR_ALL_FLAG;
			return CMD_TIMEOUT;
		}

		// Check for CRC failure
		if((SDMMC1->STA & SDMMC_STA_CCRCFAIL) == SDMMC_STA_CCRCFAIL){
			// Clear flags
			SDMMC1->ICR = CLEAR_ALL_FLAG;
			return CMD_CRC_FAIL;
		}
		timeout--;
	}
	SDMMC1->ICR = CLEAR_ALL_FLAG; // Clear flag
	return CMD_OK; // Response received

}

