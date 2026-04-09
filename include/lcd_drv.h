#pragma once
/**
 * @file   lcd_drv.h
 * @brief  ECAL/SRV – I²C LCD 16×2 driver wrapper.
 *
 * Thin wrapper around LiquidCrystal_I2C for the 16×2 display.
 *
 * I²C pins (Arduino Mega)
 * ──────────────────────
 *   Pin 20 – SDA
 *   Pin 21 – SCL
 *   Default I²C address: 0x27
 */

#ifdef __cplusplus
extern "C" {
#endif

/** Initialise the I²C LCD (address 0x27, 16 cols, 2 rows). */
void lcd_init(void);

/**
 * @brief  Refresh both lines of the display.
 * @param  setpoint   Set-point angle [°].
 * @param  actual     Measured rotor angle [°].
 * @param  dir_str    Direction string: "FWD", "BWD" or "STOP".
 */
void lcd_update(int setpoint, int actual, const char *dir_str);

#ifdef __cplusplus
}
#endif
