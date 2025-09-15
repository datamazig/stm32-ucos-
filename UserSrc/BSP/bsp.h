#ifndef _BSP_DRIVER_H_
#define _BSP_DRIVER_H_

#include <stdint.h>
#include "main.h"

/*****************************************************************************
 * TYPEDEF
 * ***************************************************************************/
typedef enum {
    BSP_GPIO_USER_LED = 0,
    BSP_GPIO_USER_BUTTON,
    BSP_GPIO_USER_BUTTON1,
    BSP_GPIO_USER_BUTTON2,
} BSP_GPIO_Pin_t;

typedef void (*BSP_ISR_IndcateFunc_t)(void *params);

/*****************************************************************************
 * API
 * ***************************************************************************/
void BSP_Delay_us(uint32_t us);
void BSP_Delay_ms(uint32_t ms);

void BSP_IWDG_Reload(void);

void BSP_UART_Init(void);

void BSP_Debug_Write(uint8_t *data, uint32_t size);
int  BSP_Debug_Read(uint8_t *buf, uint32_t size);
void BSP_Debug_Reg_RX_Indicate(BSP_ISR_IndcateFunc_t rx_indicate);

void BSP_Comm_Write(uint8_t *data, uint32_t size);
int  BSP_Comm_Read(uint8_t *buf, uint32_t size);
void BSP_Comm_Reg_RX_Indicate(BSP_ISR_IndcateFunc_t rx_indicate);

void BSP_GPIO_Write(BSP_GPIO_Pin_t pin, uint32_t value);
void BSP_GPIO_Toggle(BSP_GPIO_Pin_t pin);
int  BSP_GPIO_Read(BSP_GPIO_Pin_t pin);
void BSP_GPIO_Reg_ISR(BSP_GPIO_Pin_t pin, BSP_ISR_IndcateFunc_t isr_indicate, void* arg);

#endif /* _BSP_DRIVER_H_ */
