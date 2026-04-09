#pragma once
/**
 * @file   motor_drv.h
 * @brief  ECAL/SRV – L298N H-Bridge motor driver.
 *
 * Controls a single DC motor via the L298N dual H-bridge.  The driver
 * exposes a simple directional API (forward / backward / stop) and
 * fixes the duty cycle at 50 % as required by Variant B of Lab 6.
 *
 * Pin assignment  (safe pins – no conflict with FreeRTOS timers)
 * ──────────────
 *   Pin  6  – ENA  (PWM, Timer 4 – safe on Mega)
 *   Pin  7  – IN1
 *   Pin  8  – IN2
 *
 * ENA is driven at 50 % duty cycle (PWM value = 127) at all times
 * when the motor is moving.
 */

#ifdef __cplusplus
extern "C" {
#endif

/** Possible motor directions. */
typedef enum {
    MOTOR_STOP    = 0,
    MOTOR_FORWARD = 1,
    MOTOR_BACKWARD = 2
} motor_dir_t;

/** Initialise motor pins and leave motor stopped. */
void motor_init(void);

/**
 * @brief  Set motor direction at fixed 50 % power.
 * @param  dir  MOTOR_FORWARD, MOTOR_BACKWARD or MOTOR_STOP.
 */
void motor_set_dir(motor_dir_t dir);

/** Return current direction. */
motor_dir_t motor_get_dir(void);

#ifdef __cplusplus
}
#endif
