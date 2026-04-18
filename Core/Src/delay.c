#include "delay.h"


void Delay_Init(void)
{
    SysTick->LOAD = (SystemCoreClock / 1000000) - 1;	// кол-во тактов в мкс
    SysTick->VAL  = 0;	// текущее значение (сброс)
    SysTick->CTRL = ((1 << 2) | (1 << 0));	// тактовые сигналы процессора и включение таймера
}

void Delay_us(uint32_t us)
{
    for (uint32_t i = 0; i < us; i++)
    {
        while ((SysTick->CTRL & (1 << 16)) == 0)
        {
        }
    }
}

void Delay_ms(uint32_t ms)
{
    while (ms--)
    {
        Delay_us(1000);
    }
}
