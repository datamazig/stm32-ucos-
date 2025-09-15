
#include "OS_System.h"
#include "debug.h"

#define UCOS_START_TASK_STACK_SIZE  64u
#define UCOS_START_TASK_PRIO        3u
static  OS_TCB                      TCBTaskStartup;
static  CPU_STK                     StkTaskStartup[UCOS_START_TASK_STACK_SIZE];
static  void                        TaskStartup(void *p_arg);

CPU_BOOLEAN UCOSStartup(CPU_FNCT_PTR initial_func)
{
    OS_ERR err;
    CPU_SR_ALLOC();

    OSInit(&err);

    CPU_CRITICAL_ENTER();
    OSTaskCreate(&TCBTaskStartup,
            "Main Task",
            TaskStartup,
            (void *)initial_func,
            UCOS_START_TASK_PRIO,
            &StkTaskStartup[0],
            UCOS_START_TASK_STACK_SIZE/10,
            UCOS_START_TASK_STACK_SIZE,
            0,
            0,
            DEF_NULL,
            (OS_OPT_TASK_STK_CHK | OS_OPT_TASK_STK_CLR),
            &err);
    CPU_CRITICAL_EXIT();
    OSStart(&err);
    return DEF_OK;
}

static void TaskStartup(void *p_arg)
{
    OS_ERR err;

    CPU_Init();
    //Mem_Init();
    
    #if OS_CFG_STAT_TASK_EN > 0u
    OSStatTaskCPUUsageInit(&err);
    #endif 
        
    #ifdef CPU_CFG_INT_DIS_MEAS_EN
    CPU_IntDisMeasMaxCurReset();
    #endif
        
    #if	OS_CFG_SCHED_ROUND_ROBIN_EN
    OSSchedRoundRobinCfg(DEF_ENABLED, 1, &err);  
    #endif

    (*((CPU_FNCT_PTR)(p_arg)))(DEF_NULL);

    OSTaskDel(NULL,&err);
}
