/*******************************************************************************
 * Project : 00_AVR_Project_Template
 * File    : main.c
 * Description   : Demo application for the AVR template project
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


// Define the mask
#define S3_MASK (1 << PINE0)

//------------------------------------------------------------------------------
// Description: Application entry point, runs the main loop.
// In:    -
// Out:   never returns
//------------------------------------------------------------------------------
int main(void) {

    while (1) {
        PORTD &= ~(1 << PORTD4);
        DDRD |= (1 << DDD4); // Pin4 von Port D als Ausgang
        DDRE &= ~(1 << DDE0);
        PORTE &= ~(1 << PORTE0);
        while (1) {
            if ((PINE & S3_MASK) == 0) {
                PORTD |= (1 << PORTD4);
            } else {
                PORTD &= ~(1 << PORTD4);
            }
        }
    }
}
