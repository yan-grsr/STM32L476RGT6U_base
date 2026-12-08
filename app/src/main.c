#include "main.h"

int main()
{
 	SystemCoreClockUpdate();

	Button_Init();
	// Initialize Debug Console
	USART2_Init();
	my_printf("\r\nConsole ready!\r\n");
	my_printf("SYSCLK = %d Hz\r\n", SystemCoreClock);

	SD_Init();
	while(1){

	}
	return 0;
}
