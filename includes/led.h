/*******************************************************************************
 * Project : 02_AVR_Project_Uebung7.1
 * File    : led.h
 * Description   : LED1..LED4 (D2..D5) on PD4..PD7
 * Target  : AT90USB1287 @ 1 MHz
 * Author  : Dario Scheuber | OST
 * Date    : 04.12.2026
 ******************************************************************************/

#ifndef LED_H
#define LED_H

#include <avr/io.h>
#include <stdint.h>

#define LED_PORT PORTD
#define LED_DDR DDRD
#define LED_FIRST_PIN PD4 // LED1..LED4 must stay contiguous for led_show()
#define LED_COUNT 4
#define LED_MASK (0x0F << LED_FIRST_PIN)

void led_init(void);
void led_show(uint8_t n_pattern);

#endif
