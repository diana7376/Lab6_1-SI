/**
 * @file  potentiometer_drv.cpp
 * @brief MCAL – Potentiometer ADC driver implementation.
 */

#include "potentiometer_drv.h"
#include <Arduino.h>

#define POT_PIN  A0

void pot_init(void)
{
    pinMode(POT_PIN, INPUT);
}

int pot_read_setpoint(void)
{
    int raw = analogRead(POT_PIN);                /* 0 – 1023 */
    return (int)map(raw, 0, 1023, 0, 180);        /* scale to 0–180° */
}
