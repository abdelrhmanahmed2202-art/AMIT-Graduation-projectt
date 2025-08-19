/*
 * Motor.h
 *
 *  Created on: ??þ/??þ/????
 *      Author: SCH
 */

#ifndef MOTOR_H_
#define MOTOR_H_
#include <stdint.h>
#define RIGHT_MOTOR_INPUT1 PA0
#define RIGHT_MOTOR_INPUT2 PA1
#define LEFT_MOTOR_INPUT1 PB7
#define LEFT_MOTOR_INPUT2 PB6
#define TRIG PC6
#define ECHO PD6

void trigger();
void pwm1_init();
void pwm2_init();
void speed_of_motors(uint8_t speed_left, uint8_t speed_right);
void forward();
void reverse();
void stop();
void left();
void right();
#endif /* MOTOR_H_ */
