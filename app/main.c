/*******************************************************************************
 * Project : 02_AVR_Project_Uebung7.1
 * File    : main.c
 * Description   : Uebung 7.1 - Taster, Joystick und Binaerzaehler auf D2..D5
 * Target  : AT90USB1287 @ 1 MHz
 * Author  : Dario Scheuber | OST
 * Date    : 04.12.2026
 ******************************************************************************/

#define F_CPU 1000000UL

#include <stdint.h>

#include <avr/io.h>
#include <util/delay.h>

#include "button.h"
#include "joystick.h"
#include "led.h"

// Auswahl der Aufgabe, die gebaut wird
#define TASK_BUTTONS 4  // Aufgabe 4: S3..S6 -> D2..D5
#define TASK_JOYSTICK 5 // Aufgabe 5: Joystickrichtung -> D2..D5
#define TASK_COUNTER 6  // Zusatzaufgabe: Binaerzaehler mit S3 / S4
#define TASK TASK_COUNTER

// Abtastperiode laenger als die Prellzeit der Taster (typ. < 10 ms)
#define SAMPLE_PERIOD_MS 20

#define COUNT_UP_BUTTON BUTTON_S3
#define COUNT_DOWN_BUTTON BUTTON_S4
#define COUNT_MASK 0x0F // 4 LEDs -> Zaehlbereich 0..15

//------------------------------------------------------------------------------
// Description: Aufgabe 4, zeigt S3..S6 auf D2..D5 an.
// In:    -
// Out:   -
//------------------------------------------------------------------------------
static void task_buttons(void) {
    // Bit 0..3 von button_read() entspricht direkt LED1..LED4 (D2..D5)
    led_show(button_read());
}

//------------------------------------------------------------------------------
// Description: Aufgabe 5, zeigt die Joystickrichtung an:
//              UP -> D2, DOWN -> D3, LEFT -> D4, RIGHT -> D5, SELECT -> alle.
// In:    -
// Out:   -
//------------------------------------------------------------------------------
static void task_joystick(void) {
    uint8_t n_joy = joystick_read();

    if (n_joy & JOY_SELECT) {
        led_show(0x0F);
    } else {
        led_show(n_joy); // JOY_UP..JOY_RIGHT liegen auf Bit 0..3
    }
}

//------------------------------------------------------------------------------
// Description: Zusatzaufgabe, zaehlt bei jeder fallenden Flanke von S3 hoch
//              und von S4 runter, Zaehlerwert binaer auf D2..D5.
// In:    -
// Out:   -
//------------------------------------------------------------------------------
static void task_counter(void) {
    static uint8_t n_count = 0;
    static uint8_t n_prev = 0;
    uint8_t n_now = button_read();
    // Flanke: jetzt gedrueckt UND vorher nicht gedrueckt
    uint8_t _n_edge = n_now & ~n_prev;

    n_prev = n_now;

    if (_n_edge & COUNT_UP_BUTTON) {
        n_count = (n_count + 1) & COUNT_MASK; // 15 -> 0
    }
    if (_n_edge & COUNT_DOWN_BUTTON) {
        n_count = (n_count - 1) & COUNT_MASK; // 0 -> 15
    }
    led_show(n_count);
}

//------------------------------------------------------------------------------
// Description: Application entry point, runs the selected task periodically.
// In:    -
// Out:   never returns
//------------------------------------------------------------------------------
int main(void) {
    led_init();
    button_init();
    joystick_init();

    while (1) {
        // Konstante Bedingung: der Compiler entfernt die anderen Zweige
        if (TASK == TASK_BUTTONS) {
            task_buttons();
        } else if (TASK == TASK_JOYSTICK) {
            task_joystick();
        } else {
            task_counter();
        }
        _delay_ms(SAMPLE_PERIOD_MS);
    }
}
