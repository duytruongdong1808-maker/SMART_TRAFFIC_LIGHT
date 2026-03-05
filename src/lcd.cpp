#include "lcd.h"
#include "sensor.h"
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// LCD I2C: address 0x27, 16 cols, 2 rows
static LiquidCrystal_I2C lcd(0x27, 16, 2);

static void print_padded(const char *s) {
  char buf[17];
  snprintf(buf, sizeof(buf), "%-16s", s);
  lcd.print(buf);
}

void lcd_init() {
  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  print_padded("SMART TRAFFIC");
  lcd.setCursor(0, 1);
  print_padded("Starting...");
}

void lcdTask(void *pv) {
  (void)pv;

  for (;;) {
    float t = 0, h = 0;
    int light = 0;
    sensor_get_latest_all(&t, &h, &light);

    // Line 1: T:28.6C H:65%
    char line1[32];
    snprintf(line1, sizeof(line1), "T:%4.1fC H:%2.0f%%", t, h);

    // Line 2: L:72%
    char line2[32];
    snprintf(line2, sizeof(line2), "L:%3d%%", light);

    lcd.setCursor(0, 0);
    print_padded(line1);

    lcd.setCursor(0, 1);
    print_padded(line2);

    vTaskDelay(pdMS_TO_TICKS(1000));
  }
}