#pragma once
/**
 * @file   stdio_drv.h
 * @brief  MCAL – STDIO driver (AVR UART ↔ printf/scanf via fdev).
 *
 * Wraps the AVR-libc fdev_setup_stream approach so that all higher
 * layers can use printf() / scanf() transparently over the Arduino
 * hardware serial port (Serial, 115200 baud).
 *
 * NOTE: Call stdio_init() from setup() BEFORE vTaskStartScheduler().
 *       Do NOT call it from a FreeRTOS task context.
 */

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Initialise UART and redirect stdout/stdin to it.
 *        Uses Arduino delay() internally – safe to call before the
 *        FreeRTOS scheduler starts.
 */
void stdio_init(void);

#ifdef __cplusplus
}
#endif
