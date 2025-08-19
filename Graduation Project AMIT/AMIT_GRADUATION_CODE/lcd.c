#include "lcd.h"
#include <avr/io.h>
#include <util/delay.h>
void lcd_enable_pulse() {
    LCD_CTRL_PORT |= (1 << EN);
    _delay_us(1);
    LCD_CTRL_PORT &= ~(1 << EN);
    _delay_us(100);
}//enables control

void lcd_send_nibble(uint8_t nibble) {
    // Clear D4-D7
    LCD_DATA_PORT &= 0x0F;
    // Set D4-D7 with upper nibble
    LCD_DATA_PORT |= (nibble & 0xF0);
    lcd_enable_pulse();
}
void lcd_send_command(uint8_t cmd) {
    LCD_CTRL_PORT &= ~(1 << RS); // Command mode
    LCD_CTRL_PORT &= ~(1 << RW); // Write mode

    lcd_send_nibble(cmd);              // Send high nibble
    lcd_send_nibble(cmd << 4);         // Send low nibble
    _delay_ms(2);
}
void lcd_send_data(uint8_t data) {
    LCD_CTRL_PORT |= (1 << RS);  // Data mode
    LCD_CTRL_PORT &= ~(1 << RW); // Write mode

    lcd_send_nibble(data);              // Send high nibble
    lcd_send_nibble(data << 4);         // Send low nibble
    _delay_ms(2);
}
void lcd_init() {
    // Set control and data pins as output
    LCD_CTRL_DDR |= (1 << RS) | (1 << RW) | (1 << EN);
    LCD_DATA_DDR |= 0xF0; // PA4-PA7 as output

    _delay_ms(20); // Wait for LCD to power up

    // Initialization in 4-bit mode
    lcd_send_nibble(0x30);
    _delay_ms(5);
    lcd_send_nibble(0x30);
    _delay_us(200);
    lcd_send_nibble(0x30);
    _delay_us(200);
    lcd_send_nibble(0x20); // 4-bit mode
    _delay_us(200);

    // Function set: 4-bit, 2 lines, 5x8 font
    lcd_send_command(0x28);
    // Display ON, Cursor OFF, Blink ON
    lcd_send_command(0x0F);
    // Clear display
    lcd_send_command(0x01);
    _delay_ms(2);
    // Entry mode set
    lcd_send_command(0x06);
}
void lcd_send_string(const char* str) {
    while (*str) {// get the current character//as long as its not null
        lcd_send_data(*str);// send the derefrenced char like the first letter
        str++;// next letter
    }
}
