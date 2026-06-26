/*
 * lcd_i2c.h
 *
 *  Created on: Jun 24, 2026
 *      Author: igor
 */

#ifndef LCD_I2C_H
#define LCD_I2C_H

#include "stm32f4xx_hal.h"

void LCD_Init(void);
void LCD_Send_String(char *str);
void LCD_Set_Cursor(uint8_t row, uint8_t col);
void LCD_Clear(void);

#endif
