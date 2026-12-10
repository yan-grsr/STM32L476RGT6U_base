#include "main.h"

int main()
{
	sd_card_t sd;
	uint8_t err;

 	SystemCoreClockUpdate();

	Button_Init();
	// Initialize Debug Console
	USART2_Init();
	my_printf("\r\nConsole ready!\r\n");
	my_printf("SYSCLK = %d Hz\r\n", SystemCoreClock);

	//I2C3_Init();
	//my_printf("%d",(int16_t)(LPS25HB_Read_Temperature_degC()));

	SD_Init();

	for (int i = 0 ; i < 100000 ; i++); //wait

	// Send command
	err = SD_Send_Cmd(CMD55_APP_CMD, 0, 0, sd);

	my_printf("err = %d\r\n", err);
	return 0;
}
