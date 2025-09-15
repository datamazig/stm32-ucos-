#ifndef _OS_SYSTEM_H_
#define _OS_SYSTEM_H_

/**********************************************************************************************************
*                                         STANDARD LIBRARIES
**********************************************************************************************************/
#include  <stdio.h>
#include  <string.h>
#include  <ctype.h>
#include  <stdlib.h>
#include  <stdarg.h>
#include  <math.h>

/**********************************************************************************************************
*                                                 OS
**********************************************************************************************************/
#include  "os.h"

/**********************************************************************************************************
*                                              LIBRARIES
**********************************************************************************************************/
#include  "cpu.h"
#include  "lib_def.h"
#include  "lib_ascii.h"
#include  "lib_math.h"
#include  "lib_mem.h"
#include  "lib_str.h"

/**********************************************************************************************************
*                                              APP / BSP
**********************************************************************************************************/
#include  "os_cfg.h"
#include  "app_cfg.h"
#include  "os_bsp.h"

/*==========================================================================*/
/* USER DEFINITIONS */
/*==========================================================================*/
#define CREATE_THREAD_RESOURCE(ThrName, ThrPrio, ThrStkSize) \
  const CPU_STK_SIZE ThrStkSize_##ThrName = ThrStkSize; \
  const OS_PRIO      ThrPrio_##ThrName = ThrPrio; \
  OS_TCB      ThrTCB_##ThrName; \
  CPU_STK     ThrStk_##ThrName[ThrStkSize]

#define THREAD_NAME(ThrName)      #ThrName
#define THREAD_TCB(ThrName)       ThrTCB_##ThrName
#define THREAD_PRIO(ThrName)      ThrPrio_##ThrName
#define THREAD_PRIO(ThrName)      ThrPrio_##ThrName
#define THREAD_STK(ThrName)       ThrStk_##ThrName
#define THREAD_STK_SIZE(ThrName)  ThrStkSize_##ThrName
/*==========================================================================*/

#define TASK_PRIO_APPLICATION_BASE                 16u
enum ApplicationID {
    THREAD_PRIO_GRP_UTILS = TASK_PRIO_APPLICATION_BASE,
    THREAD_PRIO_GRP_TEST,
};

/**********************************************************************************************************
*                                              APP TASK
**********************************************************************************************************/
CPU_BOOLEAN UCOSStartup(CPU_FNCT_PTR initial_func);

#endif /* _OS_SYSTEM_H_ */
