#include <Arduino.h>
#include "traffic.h"
#include "sensor.h"
#include "mqtt.h"
#include "lcd.h"

void setup() {
  Serial.begin(115200);

  traffic_init();
  sensor_init();
  mqtt_init();
  lcd_init();

  xTaskCreate(sensorTask,  "Sensor Task",  4096, NULL, 2, NULL);
  xTaskCreate(trafficTask, "Traffic Task", 4096, NULL, 2, NULL);
  xTaskCreate(mqttTask, "MQTT Task", 4096, NULL, 1, NULL);
  xTaskCreate(lcdTask, "LCD Task", 4096, NULL, 1, NULL);

}

void loop() {}