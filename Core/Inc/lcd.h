#ifndef LCD_HEADER
#define LCD_HEADER

#include "stm32f4xx.h"
#include <stdint.h>

// LCD pinout
#define RS 			10
#define EN			11
#define PIN_DB4 	4
#define PIN_DB5 	5
#define PIN_DB6 	6
#define PIN_DB7 	7
#define REG_OUT		GPIOA->ODR

void LCD_Pulse_EN(void);
void Send_Byte(uint8_t, uint8_t );
void Clear_LCD(void);
void Set_Cursor_LCD(uint8_t, uint8_t);
void Print_Str(char*);
void Init_GPIO_LCD(void);
void Init_LCD(void);


#endif // LCD_HEADER
