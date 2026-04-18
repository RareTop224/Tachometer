#include "lcd.h"
#include "delay.h"

// EN signal
void LCD_Pulse_EN(void)
{
    REG_OUT |= (1 << EN);
    Delay_us(1);
    REG_OUT &= ~(1 << EN);
    Delay_us(50);
}

// Обрабатываем байт для записи/команды LCD
//void Send_Byte(uint8_t byte, uint8_t isFlag){
//	// command or write data
//	if(isFlag){
//		REG_OUT |= (1 << RS);
//	}
//	else{
//		REG_OUT &= ~(1 << RS);
//	}
//
//	//старшая часть битов
//	REG_OUT &= ~(0xF0);		// очищаем только старшие тетрады DB7-DB4
//	REG_OUT |= (byte & 0xF0) ;
//
//	LCD_Pulse_EN();
//
//	// младшая часть битов
//	REG_OUT &= ~(0xF0);
//	REG_OUT |= ((byte & 0x0F) << 4);
//
//	LCD_Pulse_EN();
//}

void Send_Nibble(uint8_t nibble, uint8_t isData)
{
    if (isData) {
        REG_OUT |= (1 << RS);
    } else {
        REG_OUT &= ~(1 << RS);
    }

    REG_OUT &= ~(0xF0);
    REG_OUT |= ((nibble & 0x0F) << 4);

    LCD_Pulse_EN();
}

void Send_Byte(uint8_t byte, uint8_t isData)
{
    if (isData) {
        REG_OUT |= (1 << RS);
    } else {
        REG_OUT &= ~(1 << RS);
    }

    REG_OUT &= ~(0xF0);
    REG_OUT |= (byte & 0xF0);
    LCD_Pulse_EN();

    REG_OUT &= ~(0xF0);
    REG_OUT |= ((byte & 0x0F) << 4);
    LCD_Pulse_EN();
}

// Очистка экрана
void Clear_LCD(void){
	Send_Byte(0x01, 0);		 // clear screen and return
	Delay_ms(2);
}

// Установка позиции курсора
void Set_Cursor_LCD(uint8_t row, uint8_t col){
    uint8_t address;

    if (row == 0) {
        address = 0x00 + col;
    } else {
        address = 0x40 + col;
    }

    Send_Byte(0x80 | address, 0);
}

// Печать строки
void Print_Str(char *string)
{

    while ((string != 0) && (*string != 0))
    {
        Send_Byte(*string, 1);
        string++;
    }
}

void Init_GPIO_LCD(void){
	RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;

	GPIOA->MODER &= ~(0b11 << (PIN_DB7 * 2));
	GPIOA->MODER |= (0b01 << (PIN_DB7 * 2));	// output PA7
	GPIOA->MODER &= ~(0b11 << (PIN_DB6 * 2));
	GPIOA->MODER |= (0b01 << (PIN_DB6 * 2));	// output PA6
	GPIOA->MODER &= ~(0b11 << (PIN_DB5 * 2));
	GPIOA->MODER |= (0b01 << (PIN_DB5 * 2));	// output PA5
	GPIOA->MODER &= ~(0b11 << (PIN_DB4 * 2));
	GPIOA->MODER |= (0b01 << (PIN_DB4 * 2));	// output PA4
	GPIOA->MODER &= ~(0b11 << (RS * 2));
	GPIOA->MODER |= (0b01 << (RS * 2));		// output RS
	GPIOA->MODER &= ~(0b11 << (EN * 2));
	GPIOA->MODER |= (0b01 << (EN * 2));		// output EN

	// output push-pull
	GPIOA->OTYPER &= ~(1 << PIN_DB7);
	GPIOA->OTYPER &= ~(1 << PIN_DB6);
	GPIOA->OTYPER &= ~(1 << PIN_DB5);
	GPIOA->OTYPER &= ~(1 << PIN_DB4);
	GPIOA->OTYPER &= ~(1 << RS);
	GPIOA->OTYPER &= ~(1 << EN);

	// pull-up
    GPIOA->PUPDR &= ~(0b11 << (PIN_DB7 * 2));
    GPIOA->PUPDR |=  (0b01 << (PIN_DB7 * 2));
    GPIOA->PUPDR &= ~(0b11 << (PIN_DB6 * 2));
    GPIOA->PUPDR |=  (0b01 << (PIN_DB6 * 2));
    GPIOA->PUPDR &= ~(0b11 << (PIN_DB5 * 2));
    GPIOA->PUPDR |=  (0b01 << (PIN_DB5 * 2));
    GPIOA->PUPDR &= ~(0b11 << (PIN_DB4 * 2));
    GPIOA->PUPDR |=  (0b01 << (PIN_DB4 * 2));
    GPIOA->PUPDR &= ~(0b11 << (RS * 2));
    GPIOA->PUPDR |=  (0b01 << (RS * 2));
    GPIOA->PUPDR &= ~(0b11 << (EN * 2));
    GPIOA->PUPDR |=  (0b01 << (EN * 2));
}

void Init_LCD(void){
	Init_GPIO_LCD();

	Delay_ms(20);

    // Use command for initialization sequence LCD
    Send_Nibble(0x03, 0);
    Delay_ms(5);

    Send_Nibble(0x03, 0);
    Delay_us(150);

    Send_Nibble(0x03, 0);
    Delay_us(150);

    Send_Nibble(0x02, 0);
    Delay_us(150);

    Send_Byte(0x28, 0);
    Send_Byte(0x08, 0);
    Send_Byte(0x01, 0);
    Delay_ms(2);
    Send_Byte(0x06, 0);
    Send_Byte(0x0C, 0);
}

