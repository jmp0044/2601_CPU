/*
 * i2c_lcd.c
 *
 *  Created on: Mar 25, 2026
 *      Author: bakyh-jiwoo
 */

#include "i2c_lcd.h"

extern I2C_HandleTypeDef hi2c2;

uint8_t lcd_addr = (0x27 << 1);  // 기본값
#define LCD_BACKLIGHT 0x08
#define ENABLE 0x04

static void LCD_SendInternal(uint8_t data, uint8_t flags)
{
    uint8_t up = data & 0xF0;
    uint8_t lo = (data << 4) & 0xF0;

    uint8_t data_arr[4];

    data_arr[0] = up | flags | LCD_BACKLIGHT | ENABLE;
    data_arr[1] = up | flags | LCD_BACKLIGHT;
    data_arr[2] = lo | flags | LCD_BACKLIGHT | ENABLE;
    data_arr[3] = lo | flags | LCD_BACKLIGHT;

    HAL_I2C_Master_Transmit(&hi2c2, lcd_addr, data_arr, 4, HAL_MAX_DELAY);
}

static void LCD_SendCommand(uint8_t cmd)
{
    LCD_SendInternal(cmd, 0);
}

static void LCD_SendData(uint8_t data)
{
    LCD_SendInternal(data, 1);
}

void LCD_Init(void)
{
    HAL_Delay(50);

    LCD_SendCommand(0x30);
    HAL_Delay(5);
    LCD_SendCommand(0x30);
    HAL_Delay(1);
    LCD_SendCommand(0x30);
    LCD_SendCommand(0x20);

    LCD_SendCommand(0x28);
    LCD_SendCommand(0x08);
    LCD_SendCommand(0x01);
    HAL_Delay(2);
    LCD_SendCommand(0x06);
    LCD_SendCommand(0x0C);
}

void LCD_SendString(char *str)
{
    while (*str)
        LCD_SendData(*str++);
}

void LCD_SetCursor(uint8_t row, uint8_t col)
{
    uint8_t addr = (row == 0) ? 0x80 : 0xC0;
    LCD_SendCommand(addr + col);
}

void LCD_SetAddress(uint8_t addr)
{
    lcd_addr = addr;
}
