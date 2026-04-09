/**
 * @file  main.cpp
 * @brief Entry point – hardware init and FreeRTOS task creation.
 *
 * Feedback is provided by a second potentiometer on A1 (position_drv)
 * instead of an encoder, since the DC motor in this setup has no
 * encoder output. Pot A0 = set-point, Pot A1 = simulated actual position.
 */

#include <Arduino.h>
#include <Arduino_FreeRTOS.h>

#include "stdio_drv.h"
#include "potentiometer_drv.h"
#include "position_drv.h"
#include "motor_drv.h"
#include "led_drv.h"
#include "lcd_drv.h"
#include "app_data.h"
#include "tasks.h"

/* Stack sizes in words (2 bytes each on AVR) */
#define STACK_ACQUISITION  384
#define STACK_CONTROL      384
#define STACK_ACTUATION    384
#define STACK_DISPLAY      512

#define PRIO_ACQUISITION   2
#define PRIO_CONTROL       2
#define PRIO_ACTUATION     2
#define PRIO_DISPLAY       1

/* ================================================================== */
void setup(void)
{
    stdio_init();        /* UART + printf – must run before scheduler */

    pot_init();          /* A0 – set-point potentiometer */
    position_init();     /* A1 – actual position potentiometer */
    motor_init();        /* L298N motor driver */
    led_init();          /* status LEDs on pins 30/31/32 */
    lcd_init();          /* I2C LCD on pins 20/21 */

    app_data_init();     /* shared state mutex */

    Serial.print(F("[MAIN] Peripherals OK\r\n"));

    xTaskCreate(task_acquisition, "ACQ",  STACK_ACQUISITION, nullptr, PRIO_ACQUISITION, nullptr);
    xTaskCreate(task_control,     "CTRL", STACK_CONTROL,     nullptr, PRIO_CONTROL,     nullptr);
    xTaskCreate(task_actuation,   "ACT",  STACK_ACTUATION,   nullptr, PRIO_ACTUATION,   nullptr);
    xTaskCreate(task_display,     "DISP", STACK_DISPLAY,     nullptr, PRIO_DISPLAY,     nullptr);

    Serial.print(F("[MAIN] Tasks created – starting scheduler\r\n"));
}

/* ================================================================== */
void loop(void)
{
    /* Intentionally empty – all work is done inside FreeRTOS tasks. */
}

/* ================================================================== */
extern "C" void vApplicationStackOverflowHook(TaskHandle_t xTask,
                                               char *pcTaskName)
{
    (void)xTask;
    digitalWrite(7, LOW); digitalWrite(8, LOW); analogWrite(6, 0);
    digitalWrite(30, LOW); digitalWrite(31, LOW); digitalWrite(32, LOW);
    pinMode(13, OUTPUT);
    Serial.print(F("\r\n[FATAL] Stack overflow: "));
    Serial.println(pcTaskName);
    Serial.flush();
    for (;;)
    {
        for (int i = 0; i < 3; i++) { digitalWrite(13,HIGH); delay(150); digitalWrite(13,LOW); delay(150); }
        for (int i = 0; i < 3; i++) { digitalWrite(13,HIGH); delay(450); digitalWrite(13,LOW); delay(150); }
        for (int i = 0; i < 3; i++) { digitalWrite(13,HIGH); delay(150); digitalWrite(13,LOW); delay(150); }
        delay(1000);
    }
}

extern "C" void vApplicationMallocFailedHook(void)
{
    Serial.print(F("\r\n[FATAL] malloc failed – heap exhausted\r\n"));
    Serial.flush();
    pinMode(13, OUTPUT);
    for (;;) { digitalWrite(13,HIGH); delay(100); digitalWrite(13,LOW); delay(100); }
}
