/**
 * @file  control.cpp
 * @brief APP – ON/OFF hysteresis controller implementation.
 */

#include "control.h"

motor_dir_t control_onoff(int setpoint, int actual)
{
    int error = setpoint - actual;

    if (error > CTRL_HYSTERESIS_DEG)
        return MOTOR_FORWARD;
    else if (error < -CTRL_HYSTERESIS_DEG)
        return MOTOR_BACKWARD;
    else
        return MOTOR_STOP;
}
