#ifndef DELAY_H
#define DELAY_H

#include <stm32f4xx.h>

void Delay_Init(void);
void Delay_ms(uint32_t);
void Delay_us(uint32_t);

#endif
