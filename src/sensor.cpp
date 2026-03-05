#include "sensor.h"
#include "mqtt.h"
#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_AHTX0.h>

Adafruit_AHTX0 dht20;

void sensor_init() {
  Wire.begin(21, 22);

  if (!dht20.begin()) {
    Serial.println("DHT20/AHT20 not found");
    while (1) delay(10);
  }
}

void sensorTask(void *pv) {
  (void)pv;

  sensors_event_t humidity, temp;

  while (true) {
    dht20.getEvent(&humidity, &temp);

    float t = temp.temperature;
    float h = humidity.relative_humidity;

    Serial.print("Temp: ");
    Serial.println(t);

    Serial.print("Hum: ");
    Serial.println(h);

    mqtt_publish_temp(t);
    mqtt_publish_hum(h);

    vTaskDelay(pdMS_TO_TICKS(3000));
  }
}