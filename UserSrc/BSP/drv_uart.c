#include "bsp.h"
#include "stm32h7xx_hal_uart.h"
/*****************************************************************************
 * PRIVATE DEFINE
 * ***************************************************************************/
typedef struct
{
	BSP_ISR_IndcateFunc_t  rxIndicate;
    uint8_t          *data_ptr;
	const uint32_t   buf_max_size;
    uint32_t         read_index, put_index;
} UART_RxMode_t;

extern UART_HandleTypeDef huart1;


#define USART_RCV_BUFFER_SIZE           128
#define USART_TX_TIMEOUT                1000

#define HW_USART_CONSOLE_HANDLE         huart1
#define HW_USART_CONSOLE_ID             USART1


/*****************************************************************************
 * PRIVATE STATIC RESOURCE
 * ***************************************************************************/
uint8_t UART_ConsoleRcv_Buf[USART_RCV_BUFFER_SIZE];
uint8_t uartConsoleByteRcv;
UART_RxMode_t UART_ConsoleRcv = {
	.rxIndicate = NULL,
	.data_ptr = UART_ConsoleRcv_Buf,
	.buf_max_size = USART_RCV_BUFFER_SIZE,
	.read_index = 0,
	.put_index = 0,
};

uint8_t UART_CommRcv_Buf[USART_RCV_BUFFER_SIZE];
uint8_t uartCommByteRcv;
UART_RxMode_t UART_CommRcv = {
	.rxIndicate = NULL,
	.data_ptr = UART_CommRcv_Buf,
	.buf_max_size = USART_RCV_BUFFER_SIZE,
	.read_index = 0,
	.put_index = 0,
};

#define PING 0
#define PONG 1
typedef struct {
	BSP_ISR_IndcateFunc_t  rxIndicate;
	uint8_t  PingBuf[USART_RCV_BUFFER_SIZE];
	uint32_t PingLen;
	uint8_t  PongBuf[USART_RCV_BUFFER_SIZE];
	uint32_t PongLen;
	uint8_t  CurrentBuf;
} UARTPingPong_t;

/*****************************************************************************
 * PUBLIC API
 * ***************************************************************************/
void BSP_UART_Init(void)
{
	HAL_UART_Receive_DMA(&HW_USART_CONSOLE_HANDLE, &uartConsoleByteRcv, 1);
}

void BSP_Debug_Write(uint8_t *data, uint32_t size)
{
	HAL_UART_Transmit(&HW_USART_CONSOLE_HANDLE, data, size, USART_TX_TIMEOUT);
}

int BSP_Debug_Read(uint8_t *buf, uint32_t size)
{
	uint8_t  *ptr;
	int len, read_len;
	
	ptr = buf;
	len = size;
	
	while(len)
	{
		if (UART_ConsoleRcv.read_index != UART_ConsoleRcv.put_index)
		{
			/* read a character */
			*ptr++ = UART_ConsoleRcv.data_ptr[UART_ConsoleRcv.read_index];
			len--;

			/* move to next position */
			UART_ConsoleRcv.read_index ++;
			if (UART_ConsoleRcv.read_index >= USART_RCV_BUFFER_SIZE)
			{
					UART_ConsoleRcv.read_index = 0;
			}
		}
		else
		{
			*ptr = '\0';
			break;
		}
	}
	read_len = (uint32_t)ptr - (uint32_t)buf;
	
	return read_len;
}

void BSP_Debug_Reg_RX_Indicate(BSP_ISR_IndcateFunc_t rx_indicate)
{
	UART_ConsoleRcv.rxIndicate = rx_indicate;
}

/*****************************************************************************/



/*****************************************************************************
 * ISR HANDLER
 * ***************************************************************************/
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
	if(huart->Instance == HW_USART_CONSOLE_ID)
	{
		if(UART_ConsoleRcv.rxIndicate)
		{
			UART_ConsoleRcv.data_ptr[UART_ConsoleRcv.put_index] = uartConsoleByteRcv;
			UART_ConsoleRcv.put_index ++;
			if (UART_ConsoleRcv.put_index >= UART_ConsoleRcv.buf_max_size)
				UART_ConsoleRcv.put_index = 0;
			
			if (UART_ConsoleRcv.put_index == UART_ConsoleRcv.read_index)
			{
				UART_ConsoleRcv.read_index ++;
				if (UART_ConsoleRcv.read_index >= UART_ConsoleRcv.buf_max_size)
				{
						UART_ConsoleRcv.read_index = 0;
				}
			}
			
			UART_ConsoleRcv.rxIndicate(NULL);
			HAL_UART_Receive_DMA(&HW_USART_CONSOLE_HANDLE, &uartConsoleByteRcv, 1);
		}
	}
	
}
