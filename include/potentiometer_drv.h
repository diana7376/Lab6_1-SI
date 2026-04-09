#pragma once
/**
 * @file   potentiometer_drv.h
 * @brief  MCAL – Potentiometer (ADC) driver.
 *
 * Reads the wiper voltage of a 10 kΩ potentiometer connected to an
 * Arduino Mega analogue pin (default A0).  The raw 10-bit ADC value
 * (0–1023) is scaled to an engineering value representing the desired
 * rotor set-point in the range 0–180 degrees.
 *
 * Pin assignment
 * ──────────────
 *   A0  – potentiometer wiper
 *   5 V  – one end of pot
 *   GND  – other end of pot
 */

#ifdef __cplusplus
extern "C" {
#endif

/** Initialise ADC pin (set as INPUT). */
void pot_init(void);

/**
 * @brief  Read the potentiometer and return a value in [0, 180].
 * @return Set-point angle in degrees (integer).
 */
int pot_read_setpoint(void);

#ifdef __cplusplus
}
#endif
