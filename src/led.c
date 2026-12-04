/*******************************************************************************
 * Project : 02_AVR_Project_Uebung7.1
 * File    : led.c
 * Description   : LED1..LED4 (D2..D5) on PD4..PD7
 * Target  : AT90USB1287 @ 1 MHz
 * Author  : Dario Scheuber | OST
 * Date    : 04.12.2026
 ******************************************************************************/

#include "led.h"

//------------------------------------------------------------------------------
// Description: Configures the LED pins as outputs, all LEDs off.
// In:    -
// Out:   -
//------------------------------------------------------------------------------
void led_init(void) {
    LED_PORT &= ~LED_MASK; // off before the pins become outputs
    LED_DDR |= LED_MASK;
}

//------------------------------------------------------------------------------
// Description: Shows a 4 bit pattern, bit 0 = LED1 (D2) .. bit 3 = LED4 (D5).
//              Also displays a binary number 0..15 directly.
// In:    n_pattern - bit pattern, only bits 0..3 are used
// Out:   -
//------------------------------------------------------------------------------
void led_show(uint8_t n_pattern) {
    // LEDs are contiguous: one shift instead of four bit operations
    LED_PORT = (LED_PORT & ~LED_MASK) | ((n_pattern << LED_FIRST_PIN) & LED_MASK);
}
