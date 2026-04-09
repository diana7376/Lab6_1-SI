#pragma once
/**
 * @file   control.h
 * @brief  APP – ON/OFF hysteresis controller.
 *
 * Implements a classic two-position (ON/OFF) controller with symmetric
 * hysteresis band.  Given a set-point (SP) and the measured actual value
 * (AV), the controller decides whether the motor should move FORWARD,
 * BACKWARD, or STOP (within the dead-band).
 *
 * Decision logic
 * ──────────────
 *   error = SP − AV
 *   if  error >  HYSTERESIS  → FORWARD   (increase AV)
 *   if  error < −HYSTERESIS  → BACKWARD  (decrease AV)
 *   otherwise                → STOP      (within band)
 *
 * The hysteresis half-width (in degrees) is set at compile time via
 * CTRL_HYSTERESIS_DEG (default 5 °).
 */

#ifdef __cplusplus
extern "C" {
#endif

#include "motor_drv.h"   /* motor_dir_t */

#ifndef CTRL_HYSTERESIS_DEG
#  define CTRL_HYSTERESIS_DEG  5
#endif

/**
 * @brief  Compute ON/OFF control output.
 * @param  setpoint  Desired position [°].
 * @param  actual    Measured position [°].
 * @return MOTOR_FORWARD, MOTOR_BACKWARD or MOTOR_STOP.
 */
motor_dir_t control_onoff(int setpoint, int actual);

#ifdef __cplusplus
}
#endif
