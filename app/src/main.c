#include "main.h"

int main()
{
	sd_card_t sd;
	uint8_t err;

 	SystemCoreClockUpdate();

	// Initialize Debug Console
	USART2_Init();
	my_printf("\r\nConsole ready!\r\n");
	my_printf("SYSCLK = %d Hz\r\n", SystemCoreClock);

	SD_GPIO_Init();
	err = SD_Identification(sd);
	my_printf("Global err = %d\r\n",err);
	return 0;
}
