/**
 * @file  led_drv.cpp
 * @brief ECAL – Status LED driver implementation.
 */

#include "led_drv.h"
#include <Arduino.h>

#define LED_GREEN   30
#define LED_YELLOW  31
#define LED_RED     32

void led_init(void)
{
    pinMode(LED_GREEN,  OUTPUT);
    pinMode(LED_YELLOW, OUTPUT);
    pinMode(LED_RED,    OUTPUT);
    digitalWrite(LED_GREEN,  LOW);
    digitalWrite(LED_YELLOW, LOW);
    digitalWrite(LED_RED,    LOW);
}

void led_set_state(led_state_t state)
{
    digitalWrite(LED_GREEN,  state == LED_STATE_FORWARD  ? HIGH : LOW);
    digitalWrite(LED_YELLOW, state == LED_STATE_STOPPED  ? HIGH : LOW);
    digitalWrite(LED_RED,    state == LED_STATE_BACKWARD ? HIGH : LOW);
}
