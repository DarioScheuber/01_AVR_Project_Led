/*******************************************************************************
 * Project : 02_AVR_Project_Uebung7.1
 * File    : joystick.c
 * Description   : Joystick U6 (active low, COM to GND)
 * Target  : AT90USB1287 @ 1 MHz
 * Author  : Dario Scheuber | OST
 * Date    : 04.12.2026
 ******************************************************************************/

#include "joystick.h"

//------------------------------------------------------------------------------
// Description: Configures the joystick pins as inputs.
// In:    -
// Out:   -
//------------------------------------------------------------------------------
void joystick_init(void) {
    JOY_B_DDR &= ~JOY_B_MASK;
    JOY_B_PORT |= JOY_B_MASK; // PB5..PB7 have no external pull-ups
    JOY_E_DDR &= ~JOY_E_MASK;
    JOY_E_PORT &= ~JOY_E_MASK;
}

//------------------------------------------------------------------------------
// Description: Reads all joystick directions.
// In:    -
// Out:   bit set = active: JOY_UP, JOY_DOWN, JOY_LEFT, JOY_RIGHT, JOY_SELECT
//------------------------------------------------------------------------------
uint8_t joystick_read(void) {
    uint8_t _n_pin_b = ~JOY_B_PIN_REG; // active low -> 1 = active
    uint8_t _n_pin_e = ~JOY_E_PIN_REG;
    uint8_t n_state = 0;

    if (_n_pin_b & (1 << JOY_UP_PIN)) {
        n_state |= JOY_UP;
    }
    if (_n_pin_e & (1 << JOY_DOWN_PIN)) {
        n_state |= JOY_DOWN;
    }
    if (_n_pin_b & (1 << JOY_LEFT_PIN)) {
        n_state |= JOY_LEFT;
    }
    if (_n_pin_e & (1 << JOY_RIGHT_PIN)) {
        n_state |= JOY_RIGHT;
    }
    if (_n_pin_b & (1 << JOY_SELECT_PIN)) {
        n_state |= JOY_SELECT;
    }
    return n_state;
}
