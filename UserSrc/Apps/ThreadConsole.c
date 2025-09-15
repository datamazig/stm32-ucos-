#include <stdint.h>
#include "OS_System.h"
#include "bsp.h"
#include "ush.h"
#include "debug.h"
#include "ThreadConsole.h"

CREATE_THREAD_RESOURCE(ThreadConsole, THREAD_PRIO_GRP_UTILS, 512);
OS_SEM semConsole;
/*****************************************************************************
 * PRIVATE DECLARATION
 * ***************************************************************************/
static void Console_Write(uint8_t* data, uint32_t size);
static int Console_GetChar(void);
static void Console_Rcv_Indicate(void* params);

/*****************************************************************************
 * PRIVATE FUNCTION
 * ***************************************************************************/
static void Console_Write(uint8_t* data, uint32_t size)
{
	BSP_Debug_Write(data, size);
}

static int Console_GetChar()
{
    OS_ERR err;
	uint8_t ch = 0;
	
	while(BSP_Debug_Read(&ch, 1) != 1)
	{
		OSSemPend(&semConsole, 0, OS_OPT_PEND_BLOCKING, 0, &err);
	}

	return ch;
}

static void Console_Rcv_Indicate(void* params)
{
    OS_ERR err;
	OSSemPost(&semConsole, OS_OPT_POST_1, &err);
}

/*****************************************************************************
 * PUBLIC API
 * ***************************************************************************/
void ThreadConsole_ctor()
{
    OS_ERR err;
	CPU_SR_ALLOC();

	BSP_Debug_Reg_RX_Indicate(Console_Rcv_Indicate);
	USH_RegisterIO_Printf(Console_Write);
	USH_RegisterIO_Getchar(Console_GetChar);
	
    CPU_CRITICAL_ENTER();
    OSSemCreate(&semConsole, "Sem_Console", 0, &err);
    
    OSTaskCreate((OS_TCB 	* )&THREAD_TCB(ThreadConsole),
            (CPU_CHAR   *)THREAD_NAME(ThreadConsole),
            (OS_TASK_PTR )USH_Thread_Entry,
            (void       *)0,
            (OS_PRIO     )THREAD_PRIO(ThreadConsole),
            (CPU_STK    *)&THREAD_STK(ThreadConsole)[0],
            (CPU_STK_SIZE)THREAD_STK_SIZE(ThreadConsole)/10,
            (CPU_STK_SIZE)THREAD_STK_SIZE(ThreadConsole),
            (OS_MSG_QTY  )0,
            (OS_TICK     )0,
            (void       *)0,
            (OS_OPT      )OS_OPT_TASK_STK_CHK | OS_OPT_TASK_STK_CLR,
            (OS_ERR     *)&err);
    CPU_CRITICAL_EXIT();

    if(err != OS_ERR_NONE)
    {
        DEBUG("\r\nCreate ThreadConsole failed.");
    }
}
