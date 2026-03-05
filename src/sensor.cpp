#include "sensor.h"
#include "mqtt.h"
#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_AHTX0.h>

// Yolo:Bit P0 = GPIO36 (ADC)
#define LIGHT_PIN 36

Adafruit_AHTX0 dht20;

// ✅ shared data (3 sensors)
static float g_temp = 0.0f;
static float g_hum  = 0.0f;
static int   g_light = 0;

static SemaphoreHandle_t g_sensorMutex = nullptr;

// ✅ giữ tương thích với lcd.cpp hiện tại (chỉ lấy temp + hum)
void sensor_get_latest(float *t, float *h) {
  if (!t || !h) return;

  if (g_sensorMutex && xSemaphoreTake(g_sensorMutex, pdMS_TO_TICKS(50)) == pdTRUE) {
    *t = g_temp;
    *h = g_hum;
    xSemaphoreGive(g_sensorMutex);
  } else {
    *t = g_temp;
    *h = g_hum;
  }
}

// ✅ hàm mới: lấy cả 3
void sensor_get_latest_all(float *t, float *h, int *light) {
  if (!t || !h || !light) return;

  if (g_sensorMutex && xSemaphoreTake(g_sensorMutex, pdMS_TO_TICKS(50)) == pdTRUE) {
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
  analogReadResolution(12); // 0..4095

  if (!dht20.begin()) {
    Serial.println("DHT20/AHT20 not found");
    while (1) delay(10);
  }

  if (!g_sensorMutex) g_sensorMutex = xSemaphoreCreateMutex();
}

void sensorTask(void *pv) {
  (void)pv;

  sensors_event_t humidity, temp;

  while (true) {
    // --- read sensors ---
    dht20.getEvent(&humidity, &temp);

    float t = temp.temperature;
    float h = humidity.relative_humidity;

    int raw = analogRead(LIGHT_PIN);             // 0..4095
    int light = map(raw, 0, 4095, 0, 100);       // %
    light = constrain(light, 0, 100);

    // ✅ update shared values with ONE mutex (3 sensors)
    if (g_sensorMutex && xSemaphoreTake(g_sensorMutex, pdMS_TO_TICKS(50)) == pdTRUE) {
      g_temp  = t;
      g_hum   = h;
      g_light = light;
      xSemaphoreGive(g_sensorMutex);
    } else {
      // fallback
      g_temp  = t;
      g_hum   = h;
      g_light = light;
    }

    // --- debug ---
    Serial.print("Temp: ");  Serial.println(t);
    Serial.print("Hum: ");   Serial.println(h);
    Serial.print("Light: "); Serial.println(light);

    // --- publish Adafruit ---
    mqtt_publish_temp(t);
    mqtt_publish_hum(h);
    mqtt_publish_light(light);

    vTaskDelay(pdMS_TO_TICKS(3000));
  }
}