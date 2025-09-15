#include "Fifo.h"

void FIFO_Create(SFifo_t *pFF, uint8_t *arrBuff, uint16_t u16Size) {
	
	pFF->arrBuff	= arrBuff; //malloc(u16Size*sizeof(unsigned char));
	
	pFF->u16Size = 0;
	pFF->u16Head = 0;
	pFF->u16Tail = 0;
	pFF->bEnProtect    = FIFO_FALSE;
	pFF->u16ProtectPtr = 0;
	pFF->u16MaxSize    = u16Size; //sizeof(pFF->arrBuff);
}

void FIFO_Destroy(SFifo_t *pFF){
	//free(pFF->arrBuff);
}	

FifoBool_t FIFO_Push(SFifo_t *pFF, uint8_t b) {
	if(pFF->u16Size < pFF->u16MaxSize) {
		pFF->arrBuff[pFF->u16Tail] = b;
		pFF->u16Tail++;				
		if(pFF->u16Tail >= pFF->u16MaxSize) {
			pFF->u16Tail = 0;
		}
		pFF->u16Size++;

		return FIFO_TRUE;
	}	
	else{
		return FIFO_FALSE;
	}
}

FifoBool_t FIFO_Pop(SFifo_t *pFF, uint8_t *b) {
	if(pFF->u16Size != 0) {
		*b = pFF->arrBuff[pFF->u16Head];
		pFF->u16Head++;
		if(pFF->u16Head >= pFF->u16MaxSize) {
			pFF->u16Head = 0;
		}
		pFF->u16Size--;
		return FIFO_TRUE;
	}		
	*b = 0xFF;
	return FIFO_FALSE;
}

void FIFO_EnableProtect(SFifo_t *pFF) {
	pFF->bEnProtect  = FIFO_TRUE;
	pFF->u16ProtectPtr = pFF->u16Head;
}

void FIFO_DisableProtect(SFifo_t *pFF) {
	pFF->bEnProtect  = FIFO_FALSE;
}
/** @brief FIFO_RewindHead
 *			Push back the FIFO some marked protected uint8_ts.
 *			This function does not perform thread safe. User must take care of it.
 *  @param
 *  @return 
 *  @note
 */
 void FIFO_RewindHead(SFifo_t *pFF) {
	if(pFF->bEnProtect) {
		while(pFF->u16Head != pFF->u16ProtectPtr) {
			if(pFF->u16Head == 0) {
				pFF->u16Head = pFF->u16MaxSize - 1;
			}
			else {
				pFF->u16Head--;
			}
			pFF->u16Size++;
			
			if(pFF->u16Head == pFF->u16Tail)
				break;
		}
	}	
}

/** @brief 	FIFO_IsEnablePush
 *			Check if possible to push more data into the FIFO
 *  @param
 *  @return 
 *  @note
 */
FifoBool_t FIFO_IsEnablePush(SFifo_t *pFF) {
	if(  (pFF->u16Size == pFF->u16MaxSize) ||
	     (pFF->bEnProtect == FIFO_TRUE && pFF->u16Size  != 0 && pFF->u16Tail  == pFF->u16ProtectPtr) 
	  ) {		 
		return FIFO_FALSE;	    	
	}
	
	return FIFO_TRUE;
}

FifoBool_t FIFO_IsEmpty(SFifo_t *pFF) {
	return (FifoBool_t)(pFF->u16Size == 0);
}

FifoBool_t FIFO_IsFull(SFifo_t *pFF) {
	return (FIFO_IsEnablePush(pFF) ? FIFO_FALSE : FIFO_TRUE);
}

uint16_t FIFO_GetCount(SFifo_t *pFF) {
	return (pFF->u16Size);
}

void FIFO_Reset(SFifo_t *pFF) {
	pFF->u16Size = 0;
	pFF->u16Head = 0;
	pFF->u16Tail = 0;
}
