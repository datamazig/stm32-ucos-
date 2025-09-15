#include "bsp.h"
#include "ush.h"
#include "OS_System.h"

/*****************************************************************************
 * PRIVATE FUNCTION
 * ***************************************************************************/

//////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////
static int SystemReboot(int argc, char** argv)
{
    USH_Printf("System rebooting...\r\n");
    HAL_NVIC_SystemReset();
    return 0;
}


static int Uptime(int argc, char** argv)
{
    OS_ERR err;
    USH_Printf("Uptime: %d seconds\r\n", OSTimeGet(&err) / OS_CFG_TICK_RATE_HZ);
    return 0;
}





////////////////////////////////////////////////////////////////////////////////////
#define WDG_TIME_RELOAD      1000
OS_TMR tmr_ReloadIDwg;
void IWDG_Callback(OS_TMR *p_tmr, void *p_arg)
{
    (void)p_tmr;
    (void)p_arg;

    BSP_IWDG_Reload();
}

/*****************************************************************************
 * PRIVATE RESOURCE
 * ***************************************************************************/

static USH_Syscall_t system_cmd_tab[] = {
    {
        .name = "reboot",
        .desc = "Reboot the system.",
        .func = SystemReboot,
    },
    {
        .name = "uptime",
        .desc = "Show how long the system has been up.",
        .func = Uptime,
    },    
};

/*****************************************************************************
 * PUBLIC API
 * ***************************************************************************/
void SystemCommandInit()
{
    OS_ERR err;
	CPU_SR_ALLOC();

    int i;
    for(i = 0; i < sizeof(system_cmd_tab) / sizeof(system_cmd_tab[0]); i++)
    {
        USH_RegisterCommand(&system_cmd_tab[i]);
    }

    CPU_CRITICAL_ENTER();
    OSTmrCreate((OS_TMR		*)&tmr_ReloadIDwg,
                (CPU_CHAR	*)"tmrIWDG",
                (OS_TICK	 )WDG_TIME_RELOAD,
                (OS_TICK	 )WDG_TIME_RELOAD,
                (OS_OPT		 )OS_OPT_TMR_PERIODIC,
                (OS_TMR_CALLBACK_PTR)IWDG_Callback,
                (void	    *)0,
                (OS_ERR	    *)&err);
    CPU_CRITICAL_EXIT();
    OSTmrStart(&tmr_ReloadIDwg, &err);
}
