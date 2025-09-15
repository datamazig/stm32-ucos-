#include "bsp.h"
#include "stm32h7xx_hal_iwdg.h"
extern IWDG_HandleTypeDef hiwdg1;

/*
Setup:
    hiwdg.Init.Prescaler = IWDG_PRESCALER_64;
    hiwdg.Init.Reload = 3125;

Clock source for IWDG from LSI (40KHz)
-> Wdg counter clock freq: 40000 / 64 = 625
-> Reload value for 5s: 625 * 5 = 3125
*/

void BSP_IWDG_Reload(void)
{
    HAL_IWDG_Refresh(&hiwdg1);
}
