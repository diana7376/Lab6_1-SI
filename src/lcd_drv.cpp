/**
 * @file  lcd_drv.cpp
 * @brief ECAL/SRV – I²C LCD driver implementation.
 */

#include "lcd_drv.h"
#include <LiquidCrystal_I2C.h>

static LiquidCrystal_I2C lcd(0x27, 16, 2);

void lcd_init(void)
{
    lcd.init();
    lcd.backlight();
    lcd.setCursor(0, 0);
    lcd.print("  Lab6 Var-B    ");
    lcd.setCursor(0, 1);
    lcd.print("Initialising... ");
}

void lcd_update(int setpoint, int actual, const char *dir_str)
{
    char buf[17];

    /* Line 0: SP:xxx  AC:xxx */
    snprintf(buf, sizeof(buf), "SP:%-3d  AC:%-3d  ", setpoint, actual);
    lcd.setCursor(0, 0);
    lcd.print(buf);

    /* Line 1: Dir: FWD / BWD / STOP */
    snprintf(buf, sizeof(buf), "Dir: %-4s        ", dir_str);
    lcd.setCursor(0, 1);
    lcd.print(buf);
}
