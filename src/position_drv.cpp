/**
 * @file  position_drv.cpp
 * @brief MCAL – Actual position driver implementation.
 *
 * Reads a 10 kΩ potentiometer on A1 and maps the 10-bit ADC value
 * (0–1023) to an angle in degrees (0–180), matching the set-point
 * range produced by potentiometer_drv on A0.
 */

#include "position_drv.h"
#include <Arduino.h>

#define POSITION_PIN  A1

void position_init(void)
{
    pinMode(POSITION_PIN, INPUT);
}

int position_read_actual(void)
{
    int raw = analogRead(POSITION_PIN);         /* 0 – 1023 */
    return (int)map(raw, 0, 1023, 0, 180);      /* scale to 0–180° */
}
