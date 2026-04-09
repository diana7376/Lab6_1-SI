#pragma once
/**
 * @file   app_data.h
 * @brief  APP – Shared data structure and FreeRTOS IPC handles.
 *
 * Defines the SystemState struct that is exchanged between FreeRTOS
 * tasks through a mutex-protected global.  All inter-task data must be
 * accessed via app_data_get() / app_data_set() which internally take
 * and give the mutex.
 */

#include <Arduino_FreeRTOS.h>
#include <semphr.h>
#include "motor_drv.h"

#ifdef __cplusplus
extern "C" {
#endif

/** Aggregated system snapshot shared across tasks. */
typedef struct {
    int          setpoint;   /**< Desired rotor angle  [°] */
    int          actual;     /**< Measured rotor angle [°] */
    motor_dir_t  direction;  /**< Current motor command    */
} SystemState_t;

/** Initialise the mutex and zero the shared state. */
void app_data_init(void);

/** Thread-safe read of the system state. */
SystemState_t app_data_get(void);

/** Thread-safe write of the system state. */
void app_data_set(const SystemState_t *s);

#ifdef __cplusplus
}
#endif
