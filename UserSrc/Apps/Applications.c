#include "OS_System.h"
#include "bsp.h"
#include "debug.h"
//////////////////////
// Thread//
#include "SystemCommand.h"
#include "ThreadConsole.h"
#include "Threadgpio.h"
//////////////////////




void SystemThreadInit(void *arg)
{
	
	ThreadConsole_ctor();
	SystemCommandInit();
	// ModulesLoader();
	ThreadgpioInit();
}

int ApplicationLoader(void)
{
	// Init static services
	BSP_UART_Init();
	LoggerInit(BSP_Debug_Write, LOG_LEVEL_ALL);

	// Start OS Scheduler
	UCOSStartup(SystemThreadInit);
	return 0;
}
