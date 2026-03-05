#include "sensor.h"
#include "mqtt.h"
#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_AHTX0.h>

#define LIGHT_PIN 36   // Yolo:Bit P0

Adafruit_AHTX0 dht20;

// shared sensor data
static float g_temp = 0.0f;
static float g_hum  = 0.0f;
static int   g_light = 0;

static SemaphoreHandle_t g_sensorMutex = nullptr;

void sensor_get_latest(float *t, float *h, int *light) {
  if (!t || !h || !light) return;

  if (g_sensorMutex && xSemaphoreTake(g_sensorMutex, pdMS_TO_TICKS(5)) == pdTRUE) {
    *t = g_temp;
    *h = g_hum;
    *light = g_light;
    xSemaphoreGive(g_sensorMutex);
  } else {
    *t = g_temp;
    *h = g_hum;
    *light = g_light;
  }
}

void sensor_init() {

  Wire.begin(21, 22);

  pinMode(LIGHT_PIN, INPUT);
  analogReadResolution(12);

  if (!dht20.begin()) {
    Serial.println("DHT20/AHT20 not found");
    while (1) delay(10);
  }

  if (!g_sensorMutex)
    g_sensorMutex = xSemaphoreCreateMutex();
}

void sensorTask(void *pv) {
  (void)pv;

  sensors_event_t humidity, temp;

  while (true) {

    dht20.getEvent(&humidity, &temp);

    float t = temp.temperature;
    float h = humidity.relative_humidity;

    int raw = analogRead(LIGHT_PIN);
    int light = map(raw, 0, 4095, 0, 100);
    light = constrain(light, 0, 100);

    if (g_sensorMutex && xSemaphoreTake(g_sensorMutex, pdMS_TO_TICKS(5)) == pdTRUE) {
      g_temp  = t;
      g_hum   = h;
      g_light = light;
      xSemaphoreGive(g_sensorMutex);
    }

    Serial.print("Temp: ");
    Serial.println(t);

    Serial.print("Hum: ");
    Serial.println(h);

    Serial.print("Light: ");
    Serial.println(light);

    mqtt_publish_temp(t);
    mqtt_publish_hum(h);
    mqtt_publish_light(light);

    vTaskDelay(pdMS_TO_TICKS(3000));
  }
}