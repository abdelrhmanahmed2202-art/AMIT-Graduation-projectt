/*
 * lcd.h
 *
 *  Created on: ??þ/??þ/????
 *      Author: SCH
 */

#ifndef LCD_H_
#define LCD_H_
#include <stdint.h>
#define LCD_CTRL_PORT PORTB
#define LCD_CTRL_DDR  DDRB

#define LCD_DATA_PORT PORTA
#define LCD_DATA_DDR  DDRA
#define RS PB1
#define RW PB2
#define EN PB3



void lcd_enable_pulse();
void lcd_send_nibble(uint8_t nibble);
void lcd_send_command(uint8_t cmd);
void lcd_send_data(uint8_t data);
void lcd_init();
void lcd_send_string(const char* str);
#endif /* LCD_H_ */
