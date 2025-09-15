#ifndef _THREADGPIO_H_
#define _THREADGPIO_H_
#include "bsp.h"
#include <stdint.h>
#include "OS_System.h"

void ThreadgpioInit(void);
void Threadgpio(void *arg);

#endif