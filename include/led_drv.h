#pragma once
/**
 * @file   led_drv.h
 * @brief  ECAL – Status LED driver.
 *
 * Three LEDs indicate system state:
 *   - GREEN  → motor rotating FORWARD
 *   - YELLOW → motor STOPPED (within hysteresis band)
 *   - RED    → motor rotating BACKWARD
 *
 * Pin assignment  (safe pins – no conflict with FreeRTOS timers)
 * ──────────────
 *   Pin 30 – GREEN  LED  (+ 220 Ω resistor to GND)
 *   Pin 31 – YELLOW LED  (+ 220 Ω resistor to GND)
 *   Pin 32 – RED    LED  (+ 220 Ω resistor to GND)
 */

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    LED_STATE_FORWARD  = 0,   /* green  ON, others OFF */
    LED_STATE_STOPPED  = 1,   /* yellow ON, others OFF */
    LED_STATE_BACKWARD = 2    /* red    ON, others OFF */
} led_state_t;

/** Initialise LED pins as outputs and turn all off. */
void led_init(void);

/**
 * @brief  Set the active LED according to motor state.
 * @param  state  LED_STATE_FORWARD / STOPPED / BACKWARD.
 */
void led_set_state(led_state_t state);

#ifdef __cplusplus
}
#endif
