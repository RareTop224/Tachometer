#include "timer.h"

void Init_Timer(void){
	RCC->APB1ENR |= (1 << 0);

    TIM2->PSC = (SystemCoreClock / 1000000) - 1; // 1 tick = 1 us
    TIM2->ARR = 0xFFFFFFFF;
    TIM2->CNT = 0;
    TIM2->CR1 |= (1 << 0);
}
