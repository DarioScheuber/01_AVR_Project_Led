/*******************************************************************************
 * Project : 02_AVR_Project_Uebung7.1
 * File    : button.h
 * Description   : Push buttons S3..S6 (active low, 47k external pull-ups)
 * Target  : AT90USB1287 @ 1 MHz
 * Author  : Dario Scheuber | OST
 * Date    : 04.12.2026
 ******************************************************************************/

#ifndef BUTTON_H
#define BUTTON_H

#include <avr/io.h>
#include <stdint.h>

#define BUTTON_PIN_REG PINE
#define BUTTON_PORT PORTE
#define BUTTON_DDR DDRE
#define BUTTON_S3_PIN PE0
#define BUTTON_S4_PIN PE1
#define BUTTON_S5_PIN PE3 // optional on the schematic (UID)
#define BUTTON_S6_PIN PE4 // shared with joystick RIGHT
#define BUTTON_PIN_MASK                                                        \
    ((1 << BUTTON_S3_PIN) | (1 << BUTTON_S4_PIN) | (1 << BUTTON_S5_PIN) |      \
     (1 << BUTTON_S6_PIN))

// Bits in the value returned by button_read()
#define BUTTON_S3 (1 << 0)
#define BUTTON_S4 (1 << 1)
#define BUTTON_S5 (1 << 2)
#define BUTTON_S6 (1 << 3)

void button_init(void);
uint8_t button_read(void);

#endif
