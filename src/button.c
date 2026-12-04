/*******************************************************************************
 * Project : 02_AVR_Project_Uebung7.1
 * File    : button.c
 * Description   : Push buttons S3..S6 (active low, 47k external pull-ups)
 * Target  : AT90USB1287 @ 1 MHz
 * Author  : Dario Scheuber | OST
 * Date    : 04.12.2026
 ******************************************************************************/

#include "button.h"

//------------------------------------------------------------------------------
// Description: Configures S3..S6 as inputs without internal pull-ups.
// In:    -
// Out:   -
//------------------------------------------------------------------------------
void button_init(void) {
    BUTTON_DDR &= ~BUTTON_PIN_MASK;
    BUTTON_PORT &= ~BUTTON_PIN_MASK; // 47k pull-ups are on the board
}

//------------------------------------------------------------------------------
// Description: Reads S3..S6.
// In:    -
// Out:   bit set = pressed: BUTTON_S3 (bit 0) .. BUTTON_S6 (bit 3)
//------------------------------------------------------------------------------
uint8_t button_read(void) {
    uint8_t _n_pin = ~BUTTON_PIN_REG; // active low -> 1 = pressed
    uint8_t n_state = 0;

    if (_n_pin & (1 << BUTTON_S3_PIN)) {
        n_state |= BUTTON_S3;
    }
    if (_n_pin & (1 << BUTTON_S4_PIN)) {
        n_state |= BUTTON_S4;
    }
    if (_n_pin & (1 << BUTTON_S5_PIN)) {
        n_state |= BUTTON_S5;
    }
    if (_n_pin & (1 << BUTTON_S6_PIN)) {
        n_state |= BUTTON_S6;
    }
    return n_state;
}
