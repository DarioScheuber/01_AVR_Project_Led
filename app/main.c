/*******************************************************************************
 * Project : 01_AVR_Project_Led
 * File    : main.c
 * Description   : Lauflicht ueber LED1..LED4, solange S3 gedrueckt ist
 * Target  : AT90USB1287 @ 1 MHz
 * Author  : Dario Scheuber | OST
 * Date    : 13.11.2026
 ******************************************************************************/

#define F_CPU 1000000UL

// Include standard libraries
#include <float.h>
#include <limits.h>
#include <math.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

// Include AVR libraries
#include <avr/io.h>
#include <util/delay.h>

// LED1..LED4 liegen zusammenhaengend auf PD4..PD7
#define LED_FIRST_PIN PD4
#define LED_COUNT 4
#define LED_MASK ((1 << PD4) | (1 << PD5) | (1 << PD6) | (1 << PD7))

#define S3_MASK (1 << PINE0)

#define STEP_DELAY_MS 150

//------------------------------------------------------------------------------
// Description: Application entry point, runs the main loop.
// In:    -
// Out:   never returns
//------------------------------------------------------------------------------
int main(void) {
    uint8_t n_step = 0;

    PORTD &= ~LED_MASK;       // LEDs aus, bevor die Pins Ausgaenge werden
    DDRD |= LED_MASK;
    DDRE &= ~(1 << DDE0);     // S3 als Eingang
    PORTE &= ~(1 << PORTE0);  // kein interner Pull-up, 47k extern vorhanden

    while (1) {
        if ((PINE & S3_MASK) == 0) {  // S3 gedrueckt (active low)
            PORTD = (PORTD & ~LED_MASK) | (1 << (LED_FIRST_PIN + n_step));
            if (++n_step >= LED_COUNT) {
                n_step = 0;
            }
            _delay_ms(STEP_DELAY_MS);
        } else {
            PORTD &= ~LED_MASK;
            n_step = 0;  // naechster Druck startet wieder bei LED1
        }
    }
}
