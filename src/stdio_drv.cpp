/**
 * @file  stdio_drv.cpp
 * @brief MCAL – STDIO driver implementation.
 *
 * Sets up an AVR fdev_setup_stream structure that routes libc
 * printf / scanf through the Arduino HardwareSerial object.
 */

#include "stdio_drv.h"
#include <Arduino.h>
#include <stdio.h>

/* ------------------------------------------------------------------ */
/*  AVR fdev hooks                                                      */
/* ------------------------------------------------------------------ */
static int uart_putchar(char c, FILE *stream)
{
    (void)stream;
    Serial.write((uint8_t)c);
    return 0;
}

static int uart_getchar(FILE *stream)
{
    (void)stream;
    while (!Serial.available()) { /* spin */ }
    return Serial.read();
}

static FILE uart_stdout;
static FILE uart_stdin;

/* ------------------------------------------------------------------ */
void stdio_init(void)
{
    Serial.begin(115200);
    delay(200);   /* allow USB-CDC to settle – safe before scheduler */

    fdev_setup_stream(&uart_stdout, uart_putchar, nullptr, _FDEV_SETUP_WRITE);
    fdev_setup_stream(&uart_stdin,  nullptr, uart_getchar, _FDEV_SETUP_READ);

    stdout = &uart_stdout;
    stdin  = &uart_stdin;

    printf("[STDIO] initialised at 115200 baud\r\n");
}
