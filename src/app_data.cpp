/**
 * @file  app_data.cpp
 * @brief APP – Mutex-protected shared state implementation.
 */

#include "app_data.h"
#include <string.h>

static SemaphoreHandle_t g_mutex = nullptr;
static SystemState_t     g_state = {0, 0, MOTOR_STOP};

void app_data_init(void)
{
    g_mutex = xSemaphoreCreateMutex();
    memset(&g_state, 0, sizeof(g_state));
    g_state.direction = MOTOR_STOP;
}

SystemState_t app_data_get(void)
{
    SystemState_t copy;
    if (xSemaphoreTake(g_mutex, portMAX_DELAY) == pdTRUE) {
        copy = g_state;
        xSemaphoreGive(g_mutex);
    }
    return copy;
}

void app_data_set(const SystemState_t *s)
{
    if (xSemaphoreTake(g_mutex, portMAX_DELAY) == pdTRUE) {
        g_state = *s;
        xSemaphoreGive(g_mutex);
    }
}
