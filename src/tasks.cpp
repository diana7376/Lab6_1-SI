/**
 * @file  tasks.cpp
 * @brief APP – FreeRTOS task implementations.
 *
 * Each task uses vTaskDelayUntil() for accurate period enforcement.
 * Shared state is accessed only through the mutex wrappers in app_data.h.
 *
 * Tasks are staggered by 10 ms at startup so they do not all try to
 * acquire the mutex at exactly the same tick.
 *
 * Feedback source: second potentiometer on A1 (position_drv) simulates
 * actual rotor position instead of an encoder, since the DC motor used
 * in this setup has no encoder output.
 */

#include "tasks.h"
#include "app_data.h"
#include "potentiometer_drv.h"
#include "position_drv.h"
#include "motor_drv.h"
#include "led_drv.h"
#include "lcd_drv.h"
#include "control.h"

#include <Arduino_FreeRTOS.h>
#include <Arduino.h>

#define PERIOD_ACQUISITION_MS   50
#define PERIOD_CONTROL_MS       50
#define PERIOD_ACTUATION_MS     50
#define PERIOD_DISPLAY_MS      200

#define MS_TO_TICKS(ms)  ((TickType_t)((ms) / portTICK_PERIOD_MS))

/* ================================================================== */
void task_acquisition(void *pvParameters)
{
    (void)pvParameters;
    vTaskDelay(MS_TO_TICKS(10));
    TickType_t xLastWakeTime = xTaskGetTickCount();

    for (;;)
    {
        SystemState_t s = app_data_get();
        s.setpoint = pot_read_setpoint();    /* A0 → set-point  [0,180]° */
        s.actual   = position_read_actual(); /* A1 → actual pos [0,180]° */
        app_data_set(&s);
        vTaskDelayUntil(&xLastWakeTime, MS_TO_TICKS(PERIOD_ACQUISITION_MS));
    }
}

/* ================================================================== */
void task_control(void *pvParameters)
{
    (void)pvParameters;
    vTaskDelay(MS_TO_TICKS(20));
    TickType_t xLastWakeTime = xTaskGetTickCount();

    for (;;)
    {
        SystemState_t s = app_data_get();
        s.direction = control_onoff(s.setpoint, s.actual);
        app_data_set(&s);
        vTaskDelayUntil(&xLastWakeTime, MS_TO_TICKS(PERIOD_CONTROL_MS));
    }
}

/* ================================================================== */
void task_actuation(void *pvParameters)
{
    (void)pvParameters;
    vTaskDelay(MS_TO_TICKS(30));
    TickType_t xLastWakeTime = xTaskGetTickCount();

    for (;;)
    {
        SystemState_t s = app_data_get();
        motor_set_dir(s.direction);
        switch (s.direction)
        {
            case MOTOR_FORWARD:  led_set_state(LED_STATE_FORWARD);  break;
            case MOTOR_BACKWARD: led_set_state(LED_STATE_BACKWARD); break;
            default:             led_set_state(LED_STATE_STOPPED);  break;
        }
        vTaskDelayUntil(&xLastWakeTime, MS_TO_TICKS(PERIOD_ACTUATION_MS));
    }
}

/* ================================================================== */
static const char *dir_to_str(motor_dir_t d)
{
    switch (d)
    {
        case MOTOR_FORWARD:  return "FWD";
        case MOTOR_BACKWARD: return "BWD";
        default:             return "STOP";
    }
}

void task_display(void *pvParameters)
{
    (void)pvParameters;
    vTaskDelay(MS_TO_TICKS(40));
    TickType_t xLastWakeTime = xTaskGetTickCount();

    for (;;)
    {
        SystemState_t s = app_data_get();

        lcd_update(s.setpoint, s.actual, dir_to_str(s.direction));

        int output = (s.direction == MOTOR_FORWARD)  ?  1 :
                     (s.direction == MOTOR_BACKWARD) ? -1 : 0;

        Serial.print(F("SetPoint:"));
        Serial.print(s.setpoint);
        Serial.print(F(",Actual:"));
        Serial.print(s.actual);
        Serial.print(F(",Output:"));
        Serial.println(output);

        vTaskDelayUntil(&xLastWakeTime, MS_TO_TICKS(PERIOD_DISPLAY_MS));
    }
}
