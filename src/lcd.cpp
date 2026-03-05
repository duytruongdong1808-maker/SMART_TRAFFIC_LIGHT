#include "lcd.h"
#include "sensor.h"
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

static LiquidCrystal_I2C lcd(0x27, 16, 2);

static void print_padded(const char *s) {
  char buf[17];
  snprintf(buf, sizeof(buf), "%-16s", s);
  lcd.print(buf);
}

void lcd_init() {
  lcd.init();
  lcd.backlight();

  lcd.setCursor(0,0);
  print_padded("SMART TRAFFIC");

  lcd.setCursor(0,1);
  print_padded("System Start");
}

void lcdTask(void *pv) {
  (void)pv;

  for (;;) {

    float t = 0;
    float h = 0;
    int light = 0;

    sensor_get_latest(&t,&h,&light);

    char line1[17];
    snprintf(line1,sizeof(line1),"T:%4.1fC H:%2.0f%%",t,h);

    char line2[17];
    snprintf(line2,sizeof(line2),"Light:%3d%%",light);

    lcd.setCursor(0,0);
    print_padded(line1);

    lcd.setCursor(0,1);
    print_padded(line2);

    vTaskDelay(pdMS_TO_TICKS(1000));
  }
}