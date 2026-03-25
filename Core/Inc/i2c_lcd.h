/*
 * i2c_lcd.h
 *
 *  Created on: Mar 25, 2026
 *      Author: bakyh-jiwoo
 */

#ifndef __I2C_LCD_H
#define __I2C_LCD_H

#include "main.h"

void LCD_Init(void);
void LCD_SendString(char *str);
void LCD_SetCursor(uint8_t row, uint8_t col);
void LCD_SetAddress(uint8_t addr);

#endif /* INC_I2C_LCD_H_ */
