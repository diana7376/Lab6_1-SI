#pragma once
/**
 * @file   tasks.h
 * @brief  APP – FreeRTOS task declarations.
 *
 * Four independent tasks are created, each with its own recurrence period:
 *
 *   task_acquisition  (50 ms)  – reads potentiometer (SP) and encoder (AV)
 *   task_control      (50 ms)  – runs ON/OFF hysteresis controller
 *   task_actuation    (50 ms)  – drives L298N and status LEDs
 *   task_display     (200 ms)  – updates LCD and sends Serial Plotter data
 *
 * All shared data is accessed exclusively through app_data_get() /
 * app_data_set() (mutex-protected).  No task reads hardware that
 * belongs to another task's responsibility.
 */

#ifdef __cplusplus
extern "C" {
#endif

/** Acquisition task: reads SP from potentiometer, AV from encoder. */
void task_acquisition(void *pvParameters);

/** Control task: applies ON/OFF hysteresis, writes direction to state. */
void task_control(void *pvParameters);

/** Actuation task: applies motor direction and updates LEDs. */
void task_actuation(void *pvParameters);

/** Display task: refreshes LCD and prints Serial Plotter CSV. */
void task_display(void *pvParameters);

#ifdef __cplusplus
}
#endif
