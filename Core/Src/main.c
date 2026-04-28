#include "main.h"
#include "lcd.h"
#include "delay.h"
#include "stm32f4xx.h"

volatile uint32_t current_time = 0;
volatile uint32_t last_time = 0;

 void EXTI0_IRQHandler(void){
	 if(EXTI->PR & (0 << 1)){
		 EXTI->PR = (1 << 0);
	 }
 }

void Init_Periph(void){
	Delay_Init();
	Init_LCD();

	// инициализация пина для прерывания
	GPIOA->MODER &= ~(0b11 << (PINA_2 * 2));
	GPIOA->OTYPER &= ~(1 << PINA_2);
    GPIOA->PUPDR &= ~(0b11 << (PINA_2 * 2));
    GPIOA->PUPDR |=  (0b01 << (PINA_2 * 2));
}

// настройка прерывания
void Init_Interrupt(void){
	RCC->APB2ENR |= (1 << 14);	// enable SYSCFGEN

	SYSCFG->EXTICR[2] &= ~(0xF << 0);
	EXTI->IMR |= (1 << 0);
	EXTI->RTSR &= ~(1 << 0);
	EXTI->FTSR  |= (1 << 0);
	EXTI->PR = (1 << 0);

	NVIC_SetPriority(EXTI0_IRQn, 2);
	NVIC_EnableIRQ(EXTI0_IRQn);
}

//void RPM(void){
//
//}

int main(void)
{
	Init_Periph();
	Set_Cursor_LCD(0,0);
	Print_Str("Boba");

	while (1){

	}


}

