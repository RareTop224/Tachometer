#include "main.h"
#include "lcd.h"
#include "delay.h"
#include "timer.h"
#include "stm32f4xx.h"


volatile uint32_t last_time = 0;
volatile uint32_t blades = 1;	// кол-во лопастей
volatile uint32_t current_time = 0;
volatile uint32_t diff_time = 0;

 void EXTI1_IRQHandler(void){
	 if(EXTI->PR & (1 << PINA_1)){
		 current_time = TIM2->CNT;
		 diff_time  = current_time - last_time;
		 last_time = current_time;

		 EXTI->PR = (1 << PINA_1);
	 }
 }

void Init_Periph(void){
	RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;

	// инициализация пина для прерывания
	GPIOA->MODER &= ~(0b11 << (PINA_1 * 2)); // input
	GPIOA->OTYPER &= ~(1 << PINA_1);
    GPIOA->PUPDR &= ~(0b11 << (PINA_1 * 2));
    GPIOA->PUPDR |=  (0b01 << (PINA_1 * 2));

	Delay_Init();
	Init_Timer();
	Init_Interrupt();
	Init_LCD();

}

// настройка прерывания
void Init_Interrupt(void){
	RCC->APB2ENR |= (1 << 14);	// enable SYSCFGEN

	SYSCFG->EXTICR[0] &= ~(0xF << 4);

	EXTI->IMR |= (1 << PINA_1);
	EXTI->RTSR &= ~(1 << PINA_1);
	EXTI->FTSR  |= (1 << PINA_1);
	EXTI->PR = (1 << PINA_1);

	NVIC_SetPriority(EXTI1_IRQn, 2);
	NVIC_EnableIRQ(EXTI1_IRQn);
}

// считаем кол-во оборотов лопастного устройства
uint32_t Calc_RPM(void){
	if(diff_time == 0 || blades == 0) {
		return 0;
	}

	return 60000000 / (diff_time * blades);
}

int main(void)
{
	uint32_t rpm = 0;
	char string_rpm[16];

	Init_Periph();

	while (1){
		Clear_LCD();
		Set_Cursor_LCD(0,0);

		rpm = Calc_RPM();
		sprintf(string_rpm, "%lu", rpm);

		Delay_ms(1);

		Print_Str("RPM: ");
		Print_Str(string_rpm);
		Delay_ms(10);
	}
}

