#define F_CPU 16000000UL

#include <avr/io.h>
#include <util/delay.h>
#include <stdio.h>

#include "lcd.h"
#include "Motor.h"
// Motor pin definitions

#define LED0 PC2




int main(void) {
    // Set motor control pins as outputs
	lcd_init();
    DDRA |= (1<<RIGHT_MOTOR_INPUT1) | (1<<RIGHT_MOTOR_INPUT2);
    DDRB |= (1<<LEFT_MOTOR_INPUT1) | (1<<LEFT_MOTOR_INPUT2);
    // Set TRIG and LAMP as outputs
    DDRC |= (1 << TRIG) | (1<< LED0);

    // Set ECHO as input
    DDRD &= ~(1 << ECHO);
    pwm1_init();
    pwm2_init();
// Medium speed

    while (1) {
    	trigger();
    	uint16_t timeout = 60000;
        while (!(PIND & (1 << ECHO)) && timeout--);//Wait here until the ultrasonic sensor sets ECHO HIGH (i.e., the echo pulse starts), but don’t wait forever
        TCNT1 = 0; // now we count // this is working as we already called pwm1
        timeout = 60000;
        while (PIND & (1 << ECHO) && timeout--); //Now that ECHO is HIGH, wait for it to go LOW again (i.e., wait until the echo pulse ends), and count how long it stays HIGH using TCNT1

        uint16_t distance_cm = (TCNT1 /2) / 58;


        if (distance_cm > 0 && distance_cm < 15) {
            lcd_send_command(0x01); // clear display
            _delay_ms(5);
        	lcd_send_string("REVERSE & RIGHT");
            speed_of_motors(210, 210);
            PORTC |= (1 << LED0);
            stop();
            _delay_ms(200);
            reverse();
            _delay_ms(300);
            stop();
            _delay_ms(500);

            right();
            _delay_ms(300);
            stop();
            _delay_ms(1000);
        } else {
            lcd_send_command(0x01);
            _delay_ms(5);
        	lcd_send_string("FORWARD");
            PORTC &= ~(1 << LED0);
            speed_of_motors(200, 200);
            forward();
            _delay_ms(100);
            speed_of_motors(185, 185);
            forward();
            _delay_ms(900);
            stop();
            _delay_ms(500);

        }

        _delay_ms(270);
    }
}

/*
Timer1 is a 16-bit timer, and it has two control registers:

Register	Controls
TCCR1A		Output mode (like PWM output pin behavior) and part of waveform mode (WGM10/WGM11)
TCCR1B		Clock source (prescaler), and rest of waveform mode (WGM12/WGM13)


	Lower bits in TCCR1A
	Upper bits in TCCR1B

🟢 COM1B1

COM = Compare Output Mode

1 = Timer1

B = Channel B (Timer1 has A and B channels: OC1A and OC1B)

1 = Bit 1 (there’s also COM1B0)

Used in PWM to say: how should OC1B (PD4) behave when a match occurs?

🟢 WGM10, WGM12

WGM = Waveform Generation Mode

These control the PWM or counting mode of the timer.

Timer1 uses 4 bits to select PWM mode:

Bit 	Register
WGM10	TCCR1A
WGM11	TCCR1A
WGM12	TCCR1B
WGM13	TCCR1B

So if you want Fast PWM, 8-bit, you need:

WGM13 = 0
WGM12 = 1
WGM11 = 0
WGM10 = 1


Which gives you Mode 5 from the datasheet.

Action			Result
COM1B1			OC1B pin (PD4) outputs PWM (non-inverting)
WGM10 + WGM12	Selects Fast PWM 8-bit mode (Mode 5)
CS11			Starts timer with prescaler = 8




Timer2 Works Similarly (but has only one register)

Timer2 is 8-bit and uses TCCR2 (not A/B).

TCCR2 |= (1<<WGM20) | (1<<WGM21) | (1<<COM21) | (1<<CS21);


WGM20 and WGM21 = Fast PWM (Mode 3)

COM21 = Non-inverting mode

CS21 = Prescaler = 8
 */
