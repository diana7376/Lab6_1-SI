#pragma once
/**
 * @file   position_drv.h
 * @brief  MCAL – Actual position driver (second potentiometer on A1).
 *
 * In this lab setup the DC motor has no encoder. A second 10 kΩ
 * potentiometer connected to A1 is turned by hand to simulate the
 * motor shaft reaching a position. The first potentiometer (A0) sets
 * the desired position (set-point); this one reports the actual position.
 *
 * Pin assignment
 * ──────────────
 *   A1  – potentiometer wiper  (actual position feedback)
 *   5V  – one end of pot
 *   GND – other end of pot
 *
 * Output range: 0–180 degrees (matches set-point range from A0).
 */

#ifdef __cplusplus
extern "C" {
#endif

/** Initialise ADC pin A1 as INPUT. */
void position_init(void);

/**
 * @brief  Read the second potentiometer and return actual position.
 * @return Simulated rotor angle in degrees [0, 180].
 */
int position_read_actual(void);

#ifdef __cplusplus
}
#endif
