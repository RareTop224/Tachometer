#include "main.h"
#include "lcd.h"
#include "delay.h"
#include "stm32f4xx.h"

void Init_Periph(void){
	Delay_Init();
	Init_LCD();
}

int main(void)
{
	Init_Periph();
	Clear_LCD();
	Set_Cursor_LCD(0,0);
	Print_Str("HI Boba");

	while (1){

	}


}

