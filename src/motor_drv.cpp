/**
 * @file  motor_drv.cpp
 * @brief ECAL/SRV – L298N H-Bridge motor driver implementation.
 */

#include "motor_drv.h"
#include <Arduino.h>

#define MOTOR_ENA  6
#define MOTOR_IN1  7
#define MOTOR_IN2  8
#define MOTOR_PWM  127   /* 50 % of 255 */

static motor_dir_t g_dir = MOTOR_STOP;

/* ------------------------------------------------------------------ */
void motor_init(void)
{
    pinMode(MOTOR_ENA, OUTPUT);
    pinMode(MOTOR_IN1, OUTPUT);
    pinMode(MOTOR_IN2, OUTPUT);
    motor_set_dir(MOTOR_STOP);
}

void motor_set_dir(motor_dir_t dir)
{
    g_dir = dir;
    switch (dir)
    {
        case MOTOR_FORWARD:
            analogWrite(MOTOR_ENA, MOTOR_PWM);
            digitalWrite(MOTOR_IN1, HIGH);
            digitalWrite(MOTOR_IN2, LOW);
            break;

        case MOTOR_BACKWARD:
            analogWrite(MOTOR_ENA, MOTOR_PWM);
            digitalWrite(MOTOR_IN1, LOW);
            digitalWrite(MOTOR_IN2, HIGH);
            break;

        case MOTOR_STOP:
        default:
            analogWrite(MOTOR_ENA, 0);
            digitalWrite(MOTOR_IN1, LOW);
            digitalWrite(MOTOR_IN2, LOW);
            break;
    }
}

motor_dir_t motor_get_dir(void)
{
    return g_dir;
}
