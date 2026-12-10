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
#define CMD0_GO_IDLE_STATE			0
#define CMD1_SEND_OP_COND			1
#define CMD2_ALL_SEND_CID			2
#define CMD3_SET_RELATIVE_ADDR		3
#define CMD5_IO_SEND_OP_COND		5
#define CMD7_SELECT_DESELECT_CARD	7
#define CMD9_SEND_CSD				9  // not sure of the name
#define CMD10_SEND_CID				10 // not sure of the name
#define CMD11_READ_DAT_UNTIL_STOP	11
#define CMD12_STOP_TRANSMISSION		12
#define CMD13_SEND_STATUS			13
#define CMD16_SET_BLOCKEN			16
#define CMD17_READ_SINLGE_BLOCK		17
#define CMD18_READ_MULTIPLE_BLOCK	18
#define	CMD20_WRITE_DAT_UNTIL_STOP	20
#define CMD23_SET_BLOCK_COUNT		23
#define CMD24_WRITE_BLOCK			24
#define	CMD25_WRITE_MULTIPLE_BLOCK	25
#define CMD26_PROGRAM_CID			26
#define CMD27_PROGRAM_CSD			27
#define CMD28_SET_WRITE_PROT		28
#define CMD29_CLR_WRITE_PROT		29
#define CMD30_SEND_WRITE_PROT		30
#define CMD35_ERASE_GROUP_START		35
#define CMD36_ERASE_GROUP_END		36
#define CMD38_ERASE					38
#define CMD39_FAST_IO				39
#define CMD40_GO_IRQ_STATE			40
#define CMD42_LOCK_UNLOCK			42
#define CMD52_IO_RW_DIRECT			52
#define CMD53_IO_RW_EXTENDED		53
#define CMD55_APP_CMD				55
#define CMD56_GEN_CMD				56

// Application-specific command index
#define ACMD6_SET_BUS_WIDTH			6
#define ACMD13_SD_STATUS			13
#define ACMD41_SD_APP_OP_COND		41

// Responses format
#define R0 							0
#define R1							1
#define R2							2
#define R3							3
#define R4							4
#define R4b							7
#define R5							5 // MMC only
#define R6							6

// Responses size
#define NO_RESP						0 // 2 also works
#define SHORT_RESP					1
#define LONG_RESP					3

// CMD error code // May switch to enum
#define CMD_OK 						0
#define CMD_NOT_SENT				1
#define CMD_TIMEOUT					2
#define CMD_CRC_FAIL				3
#define UNSUPPORTED_RESP_FORMAT		4
#define UNDEFINED_RESP_FORMAT		5

// SD
typedef struct sd_card{
	uint32_t card_status;
	uint32_t CID[4];
	uint32_t CSD[4];
	uint32_t OCR;
	uint16_t RCA;
	uint8_t regiter_address;
	uint8_t read_register_content;
} sd_card_t;


/*
 * Description : 	Power on the LPS25HB sensor
 * Parameters :
 * Returns :
*/

void SD_Init(void);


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
