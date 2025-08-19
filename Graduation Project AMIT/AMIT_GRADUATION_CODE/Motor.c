#include "Motor.h"
#include <avr/io.h>
#include <util/delay.h>
void trigger(){
	 PORTC &= ~(1 << TRIG);    // Set TRIG low
	        _delay_us(2);
	        PORTC |= (1 << TRIG);     // Set TRIG high
	        _delay_us(10);
	        PORTC &= ~(1 << TRIG);    // Set TRIG low again
}

void pwm1_init() {//left motor
    DDRD |= (1<<PD4); // Set PD4 (OC1B) as output as here is where the pwm signal will come out

    // Fast PWM 8-bit: Mode 5
    TCCR1A |= (1<<COM1B1) | (1<<WGM10);//COM1B1 is enabled to set the PWM output to non-inverting mode: the signal starts HIGH and turns LOW when the timer value matches the value in OCR1B. This is the standard way to generate PWM
    TCCR1B |= (1<<WGM12) | (1<<CS11);  // Prescaler = 8 //non inverting: 0 to 63 is high and 64 to 255 is low, the more time its high the more time the motors consume power and timers count from 0 to 63
// compare match makes the timer go low when we reach OCR1B
    OCR1B = 0; // sets the duty cycle to 0% initially (motor is off). We can later change OCR1B to values from 0–255 to adjust the motor speed
}

// Timer2 (OC2 - PD7) initialization
void pwm2_init() {// right motor
    DDRD |= (1<<PD7); // Set PD7 (OC2) as output

    // Fast PWM: WGM21:0 = 0b11, Non-inverting
    TCCR2 |= (1<<WGM20) | (1<<WGM21) | (1<<COM21) | (1<<CS21); // Prescaler = 8
    OCR2 = 0; // Initial duty cycle
}

// Set motor speeds (0-255)
void speed_of_motors(uint8_t speed_left, uint8_t speed_right) {
    OCR1B = speed_left;
    OCR2 = speed_right;
}

// Motor movement functions
void forward(){
    PORTA |= (1<<RIGHT_MOTOR_INPUT1);
    PORTA &= ~(1<<RIGHT_MOTOR_INPUT2);
    PORTB |= (1<<LEFT_MOTOR_INPUT1);
    PORTB &= ~(1<<LEFT_MOTOR_INPUT2);
}

void reverse(){
    PORTA &= ~(1<<RIGHT_MOTOR_INPUT1);
    PORTA |= (1<<RIGHT_MOTOR_INPUT2);
    PORTB &= ~(1<<LEFT_MOTOR_INPUT1);
    PORTB |= (1<<LEFT_MOTOR_INPUT2);
}

void stop(){
    PORTA &= ~((1<<RIGHT_MOTOR_INPUT1) | (1<<RIGHT_MOTOR_INPUT2));
    PORTB &= ~((1<<LEFT_MOTOR_INPUT1) | (1<<LEFT_MOTOR_INPUT2));
}

void left(){
    // Right motor forward, left motor stop
    PORTA |= (1<<RIGHT_MOTOR_INPUT1);
    PORTA &= ~(1<<RIGHT_MOTOR_INPUT2);
    PORTB &= ~((1<<LEFT_MOTOR_INPUT1));
    PORTB |= (1<<(LEFT_MOTOR_INPUT2));
}

void right(){
    // Left motor forward, right motor stop
    PORTB |= (1<<LEFT_MOTOR_INPUT1);
    PORTB &= ~(1<<LEFT_MOTOR_INPUT2);
    PORTA &= ~((1<<RIGHT_MOTOR_INPUT1));
    PORTA |= (1<<(RIGHT_MOTOR_INPUT2));
}
/*
Feature			Normal PWM (Phase Correct)		Fast PWM
Timer counting	Up to TOP, then down to 0		Up to TOP, then reset to 0
PWM frequency	Lower (because timer counts 	twice)	Higher (faster cycles)
Waveform shape	Symmetric (phase-correct)		Asymmetric
Output update	On compare match (up & down)	On compare match (up only)
Use case		When precise timing needed		When high frequency needed
 */
