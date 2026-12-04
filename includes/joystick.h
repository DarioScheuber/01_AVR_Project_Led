/*******************************************************************************
 * Project : 02_AVR_Project_Uebung7.1
 * File    : joystick.h
 * Description   : Joystick U6 (active low, COM to GND)
 * Target  : AT90USB1287 @ 1 MHz
 * Author  : Dario Scheuber | OST
 * Date    : 04.12.2026
 ******************************************************************************/

#ifndef JOYSTICK_H
#define JOYSTICK_H

#include <avr/io.h>
#include <stdint.h>

// UP, LEFT, SELECT on port B: no pull-ups on the board
#define JOY_B_PIN_REG PINB
#define JOY_B_PORT PORTB
#define JOY_B_DDR DDRB
#define JOY_UP_PIN PB7
#define JOY_LEFT_PIN PB6
#define JOY_SELECT_PIN PB5
#define JOY_B_MASK ((1 << JOY_UP_PIN) | (1 << JOY_LEFT_PIN) | (1 << JOY_SELECT_PIN))

// DOWN, RIGHT on port E: shared with S8 / S6, 47k pull-ups on the board
#define JOY_E_PIN_REG PINE
#define JOY_E_PORT PORTE
#define JOY_E_DDR DDRE
#define JOY_DOWN_PIN PE5
#define JOY_RIGHT_PIN PE4
#define JOY_E_MASK ((1 << JOY_DOWN_PIN) | (1 << JOY_RIGHT_PIN))

// Bits in the value returned by joystick_read()
#define JOY_UP (1 << 0)
#define JOY_DOWN (1 << 1)
#define JOY_LEFT (1 << 2)
#define JOY_RIGHT (1 << 3)
#define JOY_SELECT (1 << 4)

void joystick_init(void);
uint8_t joystick_read(void);

#endif
