#pragma once
#include <Arduino.h>

void mqtt_init();
void mqtt_loop();

// Publish helpers
bool mqtt_publish_temp(float t);
bool mqtt_publish_hum(float h);
bool mqtt_publish_light(int lightPct);

// Task (optional)
void mqttTask(void *pvParameters);