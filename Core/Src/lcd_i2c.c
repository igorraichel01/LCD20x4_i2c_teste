/*
 * lcd_i2c.c
 *
 *  Created on: Jun 24, 2026
 *      Author: igor
 */


#include "lcd_i2c.h"

extern I2C_HandleTypeDef hi2c1;

#define LCD_ADDR (0x27 << 1)

#define RS 0x01
#define EN 0x04
#define BL 0x08

static void LCD_Write4Bits(uint8_t data)
{
    uint8_t buf;

    buf = data | BL;
    HAL_I2C_Master_Transmit(&hi2c1, LCD_ADDR, &buf, 1, 100);

    buf = data | EN | BL;
    HAL_I2C_Master_Transmit(&hi2c1, LCD_ADDR, &buf, 1, 100);

    HAL_Delay(1);

    buf = (data & ~EN) | BL;
    HAL_I2C_Master_Transmit(&hi2c1, LCD_ADDR, &buf, 1, 100);
}

static void LCD_Send_Cmd(uint8_t cmd)
{
    LCD_Write4Bits(cmd & 0xF0);
    LCD_Write4Bits((cmd << 4) & 0xF0);
}

static void LCD_Send_Data(uint8_t data)
{
    LCD_Write4Bits((data & 0xF0) | RS);
    LCD_Write4Bits(((data << 4) & 0xF0) | RS);
}

void LCD_Clear(void)
{
    LCD_Send_Cmd(0x01);
    HAL_Delay(2);
}

void LCD_Set_Cursor(uint8_t row, uint8_t col)
{
    uint8_t addr;

    switch(row)
    {
        case 0: addr = 0x00 + col; break;
        case 1: addr = 0x40 + col; break;
        case 2: addr = 0x14 + col; break;
        case 3: addr = 0x54 + col; break;
        default: addr = 0x00;
    }

    LCD_Send_Cmd(0x80 | addr);
}

void LCD_Send_String(char *str)
{
    while(*str)
    {
        LCD_Send_Data(*str++);
    }
}

void LCD_Init(void)
{
    HAL_Delay(50);

    LCD_Write4Bits(0x30);
    HAL_Delay(5);

    LCD_Write4Bits(0x30);
    HAL_Delay(1);

    LCD_Write4Bits(0x30);
    HAL_Delay(1);

    LCD_Write4Bits(0x20);
    HAL_Delay(1);

    LCD_Send_Cmd(0x28);
    LCD_Send_Cmd(0x0C);
    LCD_Send_Cmd(0x06);
    LCD_Send_Cmd(0x01);

    HAL_Delay(2);
}
