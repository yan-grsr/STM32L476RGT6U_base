/*
 * sd.h
 *
 *  Created on: Oct 15, 2026
 *      Author: yan
 */

#ifndef INC_SD_H_
#define INC_SD_H_

#include "bsp.h"

// Command index

// Class 0 / Basic / CMD[0-4][7-13][15]		// Response format
// Mandatory for SD memory card
#define CMD0_GO_IDLE_STATE				0	// R0
#define CMD1_SEND_OP_COND				1	// Reserved
#define CMD2_ALL_SEND_CID				2	// R2
#define CMD3_SET_RELATIVE_ADDR			3	// R6
#define CMD4_SET_DSR					4	// R0
#define CMD7_SELECT_DESELECT_CARD		7	// R1b
#define CMD8_SEND_IF_COND				8	// R7
#define CMD9_SEND_CSD					9  	// R2
#define CMD10_SEND_CID					10 	// R2
#define CMD11_VOLTAGE_SWITCH			11	// R1
#define CMD12_STOP_TRANSMISSION			12	// R1b
#define CMD13_SEND_STATUS				13	// R1
#define CMD14							14	// Reserved
#define CMD15_GO_INACTIVE_STATE			15	// R0

// Class 1 / Command queue / CMD[43-47]
// Optional
#define CMD43_Q_MANAGEMENT				43 	// R1b
#define CMD44_Q_TASK_INFO_A				44	// R1
#define CMD45_Q_TASK_INFO_B				45	// R1
#define CMD46_Q_RD_TASK					46	// R1
#define CMD47_Q_WR_TASK					47	// R1

// Class 2 / Block read / CMD[16-20][22-23]
// Mandatory for SD memory card
#define CMD16_SET_BLOCKEN				16 	// R1
#define CMD17_READ_SINLGE_BLOCK			17	// R1
#define CMD18_READ_MULTIPLE_BLOCK		18	// R1
#define CMD19_SEND_TUNING_BLOCK			19	// R1
#define	CMD20_SPEED_CLASS_CONTROL		20 	// R1b
#define CMD22_ADDRESS_EXTENSION			22	// R1
#define CMD23_SET_BLOCK_COUNT			23	// R1

// Class 3 / Reserved

// Class 4 / Block write / CMD[16][20][22-27]
// Mandatory for SD memory card
#define CMD16_SET_BLOCKEN				16 	// R1
#define	CMD20_SPEED_CLASS_CONTROL		20 	// R1b
#define CMD22_ADDRESS_EXTENSION			22	// R1
#define CMD23_SET_BLOCK_COUNT			23	// R1
#define CMD24_WRITE_BLOCK				24	// R1
#define	CMD25_WRITE_MULTIPLE_BLOCK		25	// R1
#define CMD26_PROGRAM_CID				26	// Reserved for manufacturer
#define CMD27_PROGRAM_CSD				27	// R1

// Class 5 / Erase / CMD[32-33][38]
// Mandatory for SD memory card
#define CMD32_ERASE_WR_BLK_START		32	// R1
#define CMD33_ERASE_WR_BLK_END			33	// R1
#define CMD38_ERASE						38	// R1b

// Class 6 / Write protection / CMD[28-30]
// Optional
#define CMD28_SET_WRITE_PROT			28	// R1b
#define CMD29_CLR_WRITE_PROT			29	// R1b
#define CMD30_SEND_WRITE_PROT			30	// R1

// Class 7 / Lock card / CMD[16][40][42]
// Mandatory for SD memory card except CMD40
#define CMD16_SET_BLOCK_LEN				16 	// R1
#define CMD40_GO_IRQ_STATE				40 	// R1 // Defined by DPS Specification
#define CMD42_LOCK_UNLOCK				42	// R1

// Class 8 / Application Specific / Class 8 / CMD[23][55-56] + ACMD
// Mandatory for SD memory card
#define CMD23_SET_BLOCK_COUNT			23	// R1
#define CMD55_APP_CMD					55	// R1
#define CMD56_GEN_CMD					56	// R1
// CMD 55 must be sent before ACMDs
#define ACMD1							1	// Reserved
#define ACMD2							2	// Reserved
#define ACMD3							3	// Reserved
#define ACMD4							4	// Reserved
#define ACMD5							5	// Reserved
#define ACMD6_SET_BUS_WIDTH				6	// R1
#define ACMD7							7	// Reserved
#define ACMD8							8	// Reserved
#define ACMD9							9	// Reserved
#define ACMD10							10	// Reserved
#define ACMD11							11	// Reserved
#define ACMD12							12	// Reserved
#define ACMD13_SD_STATUS				13	// R1
#define ACMD14							14	// Reserved for DPS Specification
#define ACMD15							15	// Reserved for DPS Specification
#define ACMD16							16	// Reserved for DPS Specification
#define ACMD17							17	// Reserved
#define ACMD18							18	// Reserved for SD security applications
#define ACMD19							19	// Reserved
#define ACMD20							20	// Reserved
#define ACMD21							21	// Reserved
#define ACMD22_SEND_NUM_WR_BLOCKS		22	// R1
#define ACMD23_SEND_WR_BLK_ERASE_COUNT	23 	// R1
#define ACMD24							24	// Reserved
#define ACMD25							25	// Reserved for SD security applications
#define ACMD26							26	// Reserved for SD security applications
#define ACMD27							27	// shall not use this command
#define ACMD28							28	// Reserved for DPS Specification
#define ACMD29							29	// Reserved
#define ACMD30							30	// Reserved for Security Specification
#define ACMD31							31	// Reserved for Security Specification
#define ACMD32							32	// Reserved for Security Specification
#define ACMD33							33	// Reserved for Security Specification
#define ACMD34							34	// Reserved for Security Specification
#define ACMD35							35	// Reserved for Security Specification
#define ACMD36							36	// Reserved
#define ACMD37							37	// Reserved
#define ACMD38 							38	// Reserved for SD security applications
#define ACMD39							39	// Reserved
#define ACMD40							40	// Reserved
#define ACMD41_SD_APP_OP_COND			41	// R3
#define ACMD42_SET_CLR_CARD_DETECT		42	// R1
#define ACMD43							43	// Reserved for SD security applications
#define ACMD44 							44	// Reserved for SD security applications
#define ACMD45 							45	// Reserved for SD security applications
#define ACMD46 							46	// Reserved for SD security applications
#define ACMD47 							47	// Reserved for SD security applications
#define ACMD48 							48	// Reserved for SD security applications
#define ACMD49 							49	// Reserved for SD security applications

#define ACMD51_SEND_SRC					51	// R1
#define ACMD52							52	// Reserved for Security Specification
#define ACMD53_SECURE_RECEIVE			53	// R1
#define ACMD54_SECURE_SEND				54	// R1
#define ACMD55							55	// not exist
#define ACMD56							56	// Reserved for Security Specification

// Class 9 / IO mode / CMD[5][52-53]
// Optional
#define CMD5_IO_SEND_OP_COND			5	// Reserved for IO cards
#define CMD52							52	// Reserved for IO cards
#define CMD53							53	// Reserved for IO cards
#define CMD54							54	// Reserved for IO cards


// Class 10 / Switch / CMD[6][34-37][50][57]
// Optional
#define CMD6_SWITCH_FUNC				6	// R1
#define CMD34							34	// Reserved for each command system set by CMD6
#define CMD35							35	// Reserved for each command system set by CMD6
#define CMD36							36	// Reserved for each command system set by CMD6
#define CMD37							37	// Reserved for each command system set by CMD6
#define CMD50							50
#define CMD57							57

// Class 11 / Extension / CMD[21][39][48-49][58-59]
// Optional
#define CMD21							21	// Reserved for DPS Specification
#define CMD39_SELECT_CARD_PARTITION		39	// R1b
#define CMD48_READ_EXTR_SINGLE			48	// R1
#define CMD49_WRITE_EXTR_SINGLE			49	// R1
#define CMD58_READ_EXTR_MULTI			58	// R1
#define CMD59_WRITE_EXTR_MULTI			59	// R1


// Responses format
#define R0 								0	// No response
#define R1								1	// Normal response
#define R2								2	// CID/CSD register
#define R3								3	// OCR register (ACMD41)
#define R4								4	// For SDIO card
#define R4b								8	// For SDIO card
#define R5								5 	// For SDIO card
#define R6								6	// Publish RCA response (CMD3)
#define R7								7	// Card interface condition

// Responses size
#define NO_RESP							0 	// 2 also works
#define SHORT_RESP						1
#define LONG_RESP						3

// CMD error code // May switch to enum
#define CMD_OK 							0	// No issue
#define CMD_NOT_SENT					1	// No command was sent
#define CMD_TIMEOUT						2	// Response was not received in time (64 SDMMC_CK period)
#define CMD_CRC_FAIL					3	// CRC check fail
#define UNSUPPORTED_RESP_FORMAT			4	// Response format exist but is not used for SD memory card
#define UNDEFINED_RESP_FORMAT			5	// Response format do not exist

#define CLEAR_ALL_FLAG					0x004005FF

// SD
typedef struct sd_card{
	uint32_t card_status;
	uint32_t CID[4];
	uint32_t CSD[4];
	uint32_t OCR;
	uint16_t RCA;
} sd_card_t;


/*
 * Description : 	Power on the LPS25HB sensor
 * Parameters :
 * Returns :
*/

uint8_t SD_Identification(sd_card_t sd_card);


/*
 * Description : 	Power on the LPS25HB sensor
 * Parameters :
 * Returns :
*/

void SD_GPIO_Init(void);


/*
 * Description : 	Power on the LPS25HB sensor
 * Parameters :
 * Returns :
*/

uint8_t SD_Send_Cmd(uint8_t cmd_index, uint32_t arg, uint8_t resp_format, sd_card_t sd_card);


/*
 * Description : 	Power on the LPS25HB sensor
 * Parameters :
 * Returns :
*/

uint8_t SD_Wait_Resp(void);


/*
 * Description : 	Power on the LPS25HB sensor
 * Parameters :
 * Returns :
*/

void SD_Read(void);


/*
 * Description : 	Power on the LPS25HB sensor
 * Parameters :
 * Returns :
*/

void SD_Write(void);


#endif /* INC_SD_H_ */
