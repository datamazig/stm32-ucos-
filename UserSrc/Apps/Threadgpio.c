#include "Threadgpio.h"
#include "ush.h"
CREATE_THREAD_RESOURCE(Threadgpio,THREAD_PRIO_GRP_UTILS,128);

static void gpio_common_init(void);

/// @brief Threadgpio
/// @param arg 
void Threadgpio(void *arg)
{
    
    while (1)
    {
        OS_ERR gerr;
        USH_Printf("Toggle PG7\r\n");
        HAL_GPIO_TogglePin(GPIOG,GPIO_PIN_7);
        // HAL_GPIO_TogglePin(GPIOA,GPIO_PIN_12);
        OSTimeDlyHMSM(0,0,0,500,OS_OPT_TIME_HMSM_STRICT,&gerr);
    }
}
/// @brief Init gpio pb2 thread 
/// @param  
void ThreadgpioInit(void)
{
    OS_ERR err;
	CPU_SR_ALLOC();
    gpio_common_init();
    CPU_CRITICAL_ENTER();
    
    OSTaskCreate((OS_TCB 	* )&THREAD_TCB(Threadgpio),
            (CPU_CHAR   *)THREAD_NAME(Threadgpio),
            (OS_TASK_PTR )Threadgpio,
            (void       *)0,
            (OS_PRIO     )THREAD_PRIO(Threadgpio),
            (CPU_STK    *)&THREAD_STK(Threadgpio)[0],
            (CPU_STK_SIZE)THREAD_STK_SIZE(Threadgpio)/10,
            (CPU_STK_SIZE)THREAD_STK_SIZE(Threadgpio),
            (OS_MSG_QTY  )0,
            (OS_TICK     )0,
            (void       *)0,
            (OS_OPT      )OS_OPT_TASK_STK_CHK | OS_OPT_TASK_STK_CLR,
            (OS_ERR     *)&err);

    CPU_CRITICAL_EXIT();
}
static void gpio_common_init(void)
{
    GPIO_InitTypeDef gpio;
    gpio.Mode= GPIO_MODE_OUTPUT_PP;
    gpio.Pin = GPIO_PIN_7;
    gpio.Pull = GPIO_PULLUP;
    gpio.Speed = GPIO_SPEED_HIGH;
    HAL_GPIO_Init(GPIOG,&gpio);

}
