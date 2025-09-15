#ifndef _FIFOQUEUE_
#define _FIFOQUEUE_
#include <stdint.h>

typedef uint8_t   FifoBool_t;
#define FIFO_FALSE  0
#define FIFO_TRUE   1

typedef struct {
	uint8_t		   *arrBuff;
	uint16_t 		u16MaxSize;
	uint16_t		u16Size;
	uint16_t		u16Head;
	uint16_t		u16Tail;
	FifoBool_t		bEnProtect;
	uint16_t		u16ProtectPtr;
} SFifo_t;

/************************** Function Prototypes ******************************/

void FIFO_Create(SFifo_t *pFF, uint8_t *arrBuff, uint16_t u16Size);
void FIFO_Destroy(SFifo_t *pFF);
FifoBool_t FIFO_Pop(SFifo_t *pFF, uint8_t *b);
FifoBool_t FIFO_Push(SFifo_t *pFF, uint8_t b);
void FIFO_EnableProtect(SFifo_t *pFF);
void FIFO_DisableProtect(SFifo_t *pFF);
void FIFO_RewindHead(SFifo_t *pFF);
FifoBool_t FIFO_IsEnablePush(SFifo_t *pFF);
FifoBool_t FIFO_IsEmpty(SFifo_t *pFF);
FifoBool_t FIFO_IsFull(SFifo_t *pFF);
uint16_t FIFO_GetCount(SFifo_t *pFF);
void FIFO_Reset(SFifo_t *pFF);

#endif
